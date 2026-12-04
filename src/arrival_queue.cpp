#include "arrival_queue.h"

#include <algorithm>

ArrivalQueue::ArrivalQueue() {
}

void ArrivalQueue::add(Process* process) {
    // Insert after every process arriving at the same time or earlier, so ties keep input order.
    auto position = std::upper_bound(
        processes.begin(), processes.end(), process,
        [](const Process* a, const Process* b) { return a->arrivalTime < b->arrivalTime; });
    processes.insert(position, process);
}

std::vector<Process*> ArrivalQueue::popArrived(int clock) {
    std::vector<Process*> arrived;
    while (!processes.empty() && processes.front()->arrivalTime <= clock) {
        arrived.push_back(processes.front());
        processes.erase(processes.begin());
    }
    return arrived;
}

bool ArrivalQueue::empty() const {
    return processes.empty();
}

std::size_t ArrivalQueue::size() const {
    return processes.size();
}

std::string ArrivalQueue::names() const {
    std::string result = "{";
    for (std::size_t i = 0; i < processes.size(); ++i) {
        if (i > 0) result += ", ";
        result += processes[i]->name;
    }
    return result + "}";
}
