#include "ready_queue.h"

#include <algorithm>

ReadyQueue::ReadyQueue(SchedulerType type, int levels)
    : type(type), levels(std::max(levels, 1)) {
}

void ReadyQueue::push(Process* process, int clock) {
    process->lastReadyTime = clock;
    int level = 0;
    if (type == SchedulerType::FB) {
        level = std::min(process->priorityLevel, static_cast<int>(levels.size()) - 1);
    }
    levels[level].push_back(process);
}

Process* ReadyQueue::select(int clock) {
    Process* chosen = peek(clock);
    if (chosen == nullptr) return nullptr;
    for (auto& level : levels) {
        auto found = std::find(level.begin(), level.end(), chosen);
        if (found != level.end()) {
            level.erase(found);
            break;
        }
    }
    return chosen;
}

Process* ReadyQueue::peek(int clock) const {
    // FB: the first process of the highest-priority non-empty level.
    if (type == SchedulerType::FB) {
        for (const auto& level : levels) {
            if (!level.empty()) return level.front();
        }
        return nullptr;
    }

    const std::deque<Process*>& queue = levels[0];
    if (queue.empty()) return nullptr;

    // Ties go to the process that has been in the queue longest (the earlier one).
    Process* best = queue.front();
    for (Process* process : queue) {
        switch (type) {
            case SchedulerType::FF:
                if (process->arrivalTime < best->arrivalTime) best = process;
                break;
            case SchedulerType::SP:
                if (process->serviceTime < best->serviceTime) best = process;
                break;
            case SchedulerType::SR:
                if (process->remainingTime < best->remainingTime) best = process;
                break;
            case SchedulerType::HR:
                if (responseRatio(process, clock) > responseRatio(best, clock)) best = process;
                break;
            default: // RR: front of the queue
                return best;
        }
    }
    return best;
}

void ReadyQueue::tick() {
    for (auto& level : levels) {
        for (Process* process : level) ++process->waitTime;
    }
}

bool ReadyQueue::empty() const {
    return size() == 0;
}

std::size_t ReadyQueue::size() const {
    std::size_t total = 0;
    for (const auto& level : levels) total += level.size();
    return total;
}

std::string ReadyQueue::names() const {
    std::string result = "{";
    bool first = true;
    for (const auto& level : levels) {
        for (const Process* process : level) {
            if (!first) result += ", ";
            result += process->name;
            first = false;
        }
    }
    return result + "}";
}

double ReadyQueue::responseRatio(const Process* process, int clock) const {
    // (time waiting for the processor + expected service time) / expected service time
    double waiting = clock - process->lastReadyTime;
    return (waiting + process->serviceTime) / process->serviceTime;
}
