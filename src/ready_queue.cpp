#include "ready_queue.h"

ReadyQueue::ReadyQueue(SchedulerType /*type*/, int /*levels*/) {
}

void ReadyQueue::push(Process* /*process*/, int /*clock*/) {
}

Process* ReadyQueue::select(int /*clock*/) {
    return nullptr;
}

Process* ReadyQueue::peek(int /*clock*/) const {
    return nullptr;
}

void ReadyQueue::tick() {
}

bool ReadyQueue::empty() const {
    return true;
}

std::size_t ReadyQueue::size() const {
    return 0;
}

std::string ReadyQueue::names() const {
    return "";
}

double ReadyQueue::responseRatio(const Process* /*process*/, int /*clock*/) const {
    return 0.0;
}
