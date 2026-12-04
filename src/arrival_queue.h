#ifndef ARRIVAL_QUEUE_H
#define ARRIVAL_QUEUE_H

#include <string>
#include <vector>

#include "process.h"

// Holds processes read from input.csv until the clock reaches their arrival time.
class ArrivalQueue {
public:
    ArrivalQueue();

    // Adds a process read from the input file. Keeps the queue ordered by arrival time.
    void add(Process* process);

    // Removes and returns every process whose arrivalTime equals clock, in input order.
    std::vector<Process*> popArrived(int clock);

    bool empty() const;
    std::size_t size() const;

    // Process names for verbose output, e.g. "{B, C, D}".
    std::string names() const;

private:
    std::vector<Process*> processes;
};

#endif // ARRIVAL_QUEUE_H
