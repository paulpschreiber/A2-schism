// schsim: CPU scheduler simulator.
//
// Usage: schsim [-v] -s <FF|RR|SP|SR|HR|FB> [-q <quantum>] <input.csv> <output.csv>

#include <cstdio>
#include <exception>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "arrival_queue.h"
#include "cpu.h"
#include "finish_queue.h"
#include "io_wait_queue.h"
#include "process.h"
#include "ready_queue.h"
#include "scheduler_type.h"

namespace {

// Number of priority levels for the Feedback scheduler. Other policies use one.
const int FEEDBACK_LEVELS = 16;

struct Options {
    bool verbose = false;
    SchedulerType type = SchedulerType::FF;
    int quantum = 1;
    std::string inputPath;
    std::string outputPath;
};

void printUsage() {
    std::cerr << "Usage: schsim [-v] -s <FF|RR|SP|SR|HR|FB> [-q <quantum>] <input.csv> <output.csv>\n";
}

// Parses the command line. Throws std::invalid_argument on bad input.
Options parseArgs(int argc, char** argv) {
    Options options;
    bool haveScheduler = false;
    std::vector<std::string> positional;

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-v") {
            options.verbose = true;
        } else if (arg == "-s") {
            if (++i >= argc) throw std::invalid_argument("-s needs a scheduler name");
            options.type = parseSchedulerType(argv[i]);
            haveScheduler = true;
        } else if (arg == "-q") {
            if (++i >= argc) throw std::invalid_argument("-q needs a number");
            try {
                options.quantum = std::stoi(argv[i]);
            } catch (const std::exception&) {
                throw std::invalid_argument("-q must be a number");
            }
        } else {
            positional.push_back(arg);
        }
    }

    if (!haveScheduler) throw std::invalid_argument("missing -s <scheduler>");
    if (positional.size() != 2) throw std::invalid_argument("expected an input and an output file");
    options.inputPath = positional[0];
    options.outputPath = positional[1];

    if (!usesQuantum(options.type)) {
        options.quantum = 1; // -q is ignored for schedulers that don't use it
    } else if (options.type == SchedulerType::FB) {
        if (options.quantum != 1 && options.quantum != 2)
            throw std::invalid_argument("feedback quantum must be 1 or 2");
    } else if (options.quantum < 1) {
        throw std::invalid_argument("quantum must be at least 1");
    }

    return options;
}

std::string trim(const std::string& text) {
    const char* space = " \t\r\n";
    std::size_t first = text.find_first_not_of(space);
    if (first == std::string::npos) return "";
    std::size_t last = text.find_last_not_of(space);
    return text.substr(first, last - first + 1);
}

std::vector<std::string> splitFields(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream stream(line);
    std::string field;
    while (std::getline(stream, field, ',')) fields.push_back(trim(field));
    return fields;
}

int toInt(const std::string& text, int lineNumber) {
    try {
        std::size_t used = 0;
        int value = std::stoi(text, &used);
        if (used == text.size()) return value;
    } catch (const std::exception&) {
    }
    throw std::runtime_error("line " + std::to_string(lineNumber) + ": '" + text + "' is not a number");
}

// Reads the input CSV. A line starting with '"' is a process: "name", arrival, service.
// A line starting with ',' is an I/O burst for the process above it: , start, duration.
std::vector<std::unique_ptr<Process>> readProcesses(const std::string& path) {
    std::ifstream in(path);
    if (!in) throw std::runtime_error("cannot open input file " + path);

    std::vector<std::unique_ptr<Process>> processes;
    std::string line;
    int lineNumber = 0;

    while (std::getline(in, line)) {
        ++lineNumber;
        line = trim(line);
        if (line.empty()) continue;

        std::vector<std::string> fields = splitFields(line);
        if (fields.size() != 3)
            throw std::runtime_error("line " + std::to_string(lineNumber) + ": expected 3 fields");

        if (line[0] == '"') {
            std::string name = fields[0];
            if (name.size() < 2 || name.back() != '"')
                throw std::runtime_error("line " + std::to_string(lineNumber) + ": bad process name");
            name = name.substr(1, name.size() - 2);
            processes.push_back(std::make_unique<Process>(
                name, toInt(fields[1], lineNumber), toInt(fields[2], lineNumber)));
        } else if (line[0] == ',') {
            if (processes.empty())
                throw std::runtime_error("line " + std::to_string(lineNumber) + ": I/O burst before any process");
            processes.back()->ioBursts.push_back(
                IOBurst{toInt(fields[1], lineNumber), toInt(fields[2], lineNumber)});
        } else {
            throw std::runtime_error("line " + std::to_string(lineNumber) + ": unrecognized line");
        }
    }

    return processes;
}

// "    | A | B | C |"
void printHeader(const std::vector<std::unique_ptr<Process>>& processes) {
    std::cout << "    |";
    for (const auto& process : processes) std::cout << ' ' << process->name << " |";
    std::cout << '\n';
}

// "  6:          #         | arrival = {E} ready = {D} io = {B}"
void printCycle(int clock,
                const std::vector<std::unique_ptr<Process>>& processes,
                const CPU& cpu,
                const ArrivalQueue& arrival,
                const ReadyQueue& ready,
                const IOWaitQueue& io) {
    char label[16];
    std::snprintf(label, sizeof(label), "%3d:", clock);
    std::cout << label;

    for (const auto& process : processes) {
        std::cout << (cpu.current() == process.get() ? "  # " : "    ");
    }
    std::cout << '|';

    if (!arrival.empty()) std::cout << " arrival = " << arrival.names();
    if (!ready.empty()) std::cout << " ready = " << ready.names();
    if (!io.empty()) std::cout << " io = " << io.names();
    std::cout << '\n';
}

// Decides whether the running process should give up the CPU this cycle.
// returning holds processes back from I/O this cycle that are not in the Ready Queue yet.
bool shouldPreempt(SchedulerType type, const CPU& cpu, const ReadyQueue& ready,
                   const std::vector<Process*>& returning, int clock) {
    switch (type) {
        case SchedulerType::RR:
        case SchedulerType::FB:
            return cpu.quantumExpired();
        case SchedulerType::SR: {
            int running = cpu.current()->remainingTime;
            Process* next = ready.peek(clock);
            if (next != nullptr && next->remainingTime < running) return true;
            for (const Process* process : returning) {
                if (process->remainingTime < running) return true;
            }
            return false;
        }
        default:
            return false;
    }
}

} // namespace

int main(int argc, char** argv) {
    Options options;
    std::vector<std::unique_ptr<Process>> processes;

    try {
        options = parseArgs(argc, argv);
    } catch (const std::exception& error) {
        std::cerr << "schsim: " << error.what() << '\n';
        printUsage();
        return 1;
    }

    try {
        processes = readProcesses(options.inputPath);
    } catch (const std::exception& error) {
        std::cerr << "schsim: " << error.what() << '\n';
        return 1;
    }

    int levels = options.type == SchedulerType::FB ? FEEDBACK_LEVELS : 1;
    ArrivalQueue arrival;
    ReadyQueue ready(options.type, levels);
    CPU cpu(options.type, options.quantum);
    IOWaitQueue io;
    FinishQueue finish;

    for (const auto& process : processes) arrival.add(process.get());

    if (options.verbose) printHeader(processes);

    while (true) {
        int clock = cpu.clock();

        // 1. New arrivals enter the Ready Queue.
        for (Process* process : arrival.popArrived(clock)) ready.push(process, clock);

        // 2. Processes whose I/O finished leave the I/O Wait Queue.
        std::vector<Process*> returning = io.popCompleted();

        // 3. The running process finishes, blocks for I/O, or is preempted.
        //    A preempted process re-enters the Ready Queue ahead of processes back from I/O.
        if (!cpu.isIdle()) {
            if (cpu.isFinished()) {
                finish.add(cpu.unload(), clock);
            } else if (cpu.needsIO()) {
                io.add(cpu.unload());
            } else if (shouldPreempt(options.type, cpu, ready, returning, clock)) {
                bool othersWaiting = !ready.empty() || !returning.empty();
                Process* preempted = cpu.unload();
                // Feedback only demotes a process when another one is waiting.
                if (options.type == SchedulerType::FB && othersWaiting && preempted->priorityLevel < levels - 1)
                    ++preempted->priorityLevel;
                ready.push(preempted, clock);
            }
        }

        // 4. Processes back from I/O join the Ready Queue.
        for (Process* process : returning) ready.push(process, clock);

        // 5. An idle CPU takes the next process chosen by the scheduler.
        if (cpu.isIdle() && !ready.empty()) cpu.load(ready.select(clock));

        if (options.verbose) printCycle(clock, processes, cpu, arrival, ready, io);

        // 6. Everything is done once no process is left anywhere.
        if (cpu.isIdle() && arrival.empty() && ready.empty() && io.empty()) break;

        // 7. Advance one cycle.
        ready.tick();
        io.tick();
        cpu.tick();
    }

    if (!finish.writeCSV(options.outputPath)) {
        std::cerr << "schsim: cannot write output file " << options.outputPath << '\n';
        return 1;
    }

    return 0;
}
