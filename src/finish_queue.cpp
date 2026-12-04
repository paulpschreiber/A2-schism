#include "finish_queue.h"

FinishQueue::FinishQueue() {
}

void FinishQueue::add(Process* /*process*/, int /*clock*/) {
}

double FinishQueue::meanTurnaround() const {
    return 0.0;
}

double FinishQueue::meanNormalizedTurnaround() const {
    return 0.0;
}

bool FinishQueue::writeCSV(const std::string& /*path*/) const {
    return false;
}

bool FinishQueue::empty() const {
    return true;
}

std::size_t FinishQueue::size() const {
    return 0;
}
