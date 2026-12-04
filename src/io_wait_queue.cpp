#include "io_wait_queue.h"

IOWaitQueue::IOWaitQueue() {
}

void IOWaitQueue::add(Process* process) {
    process->ioRemaining = process->ioBursts[process->nextIO].duration;
    ++process->nextIO;
    processes.push_back(process);
}

void IOWaitQueue::tick() {
    for (Process* process : processes) {
        --process->ioRemaining;
        ++process->waitTime;
    }
}

std::vector<Process*> IOWaitQueue::popCompleted() {
    std::vector<Process*> completed;
    std::vector<Process*> waiting;
    for (Process* process : processes) {
        if (process->ioRemaining <= 0) {
            completed.push_back(process);
        } else {
            waiting.push_back(process);
        }
    }
    processes = waiting;
    return completed;
}

bool IOWaitQueue::empty() const {
    return processes.empty();
}

std::size_t IOWaitQueue::size() const {
    return processes.size();
}

std::string IOWaitQueue::names() const {
    std::string result = "{";
    for (std::size_t i = 0; i < processes.size(); ++i) {
        if (i > 0) result += ", ";
        result += processes[i]->name;
    }
    return result + "}";
}
