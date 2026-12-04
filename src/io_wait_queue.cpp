#include "io_wait_queue.h"

IOWaitQueue::IOWaitQueue() {
}

void IOWaitQueue::add(Process* /*process*/) {
}

void IOWaitQueue::tick() {
}

std::vector<Process*> IOWaitQueue::popCompleted() {
    return {};
}

bool IOWaitQueue::empty() const {
    return true;
}

std::size_t IOWaitQueue::size() const {
    return 0;
}

std::string IOWaitQueue::names() const {
    return "";
}
