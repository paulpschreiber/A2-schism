#include "arrival_queue.h"

ArrivalQueue::ArrivalQueue() {
}

void ArrivalQueue::add(Process* /*process*/) {
}

std::vector<Process*> ArrivalQueue::popArrived(int /*clock*/) {
    return {};
}

bool ArrivalQueue::empty() const {
    return true;
}

std::size_t ArrivalQueue::size() const {
    return 0;
}

std::string ArrivalQueue::names() const {
    return "";
}
