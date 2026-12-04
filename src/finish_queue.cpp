#include "finish_queue.h"

#include <cstdio>

FinishQueue::FinishQueue() {
}

void FinishQueue::add(Process* process, int clock) {
    process->finishTime = clock;
    processes.push_back(process);
}

double FinishQueue::meanTurnaround() const {
    if (processes.empty()) return 0.0;
    double total = 0.0;
    for (const Process* process : processes) total += process->turnaround();
    return total / processes.size();
}

double FinishQueue::meanNormalizedTurnaround() const {
    if (processes.empty()) return 0.0;
    double total = 0.0;
    for (const Process* process : processes) total += process->normalizedTurnaround();
    return total / processes.size();
}

bool FinishQueue::writeCSV(const std::string& path) const {
    // Binary mode so Windows writes "\n" line endings, matching the expected files.
    std::FILE* out = std::fopen(path.c_str(), "wb");
    if (out == nullptr) return false;

    std::fprintf(out, "\"name\", \"arrival time\", \"service time\", \"start time\", "
                      "\"total wait time\", \"finish time\", \"turnaround time\", "
                      "\"normalized turnaround\"\n");
    for (const Process* process : processes) {
        std::fprintf(out, "\"%s\", %d, %d, %d, %d, %d, %d, %.2f\n",
                     process->name.c_str(), process->arrivalTime, process->serviceTime,
                     process->startTime, process->waitTime, process->finishTime,
                     process->turnaround(), process->normalizedTurnaround());
    }
    std::fprintf(out, "%.2f, %.2f\n", meanTurnaround(), meanNormalizedTurnaround());

    return std::fclose(out) == 0;
}

bool FinishQueue::empty() const {
    return processes.empty();
}

std::size_t FinishQueue::size() const {
    return processes.size();
}
