#ifndef IO_WAIT_QUEUE_H
#define IO_WAIT_QUEUE_H

#include <string>
#include <vector>

#include "process.h"

// Processes doing I/O. Each one returns to the Ready Queue when its burst reaches zero.
class IOWaitQueue {
public:
    IOWaitQueue();

    // Starts the process's next I/O burst and adds it to the queue.
    void add(Process* process);

    // Advances one cycle: every process's current I/O burst decreases by one
    // and its wait time increases by one.
    void tick();

    // Removes and returns every process whose I/O burst has reached zero, in queue order.
    std::vector<Process*> popCompleted();

    bool empty() const;
    std::size_t size() const;

    // Process names for verbose output, e.g. "{B}".
    std::string names() const;

private:
    std::vector<Process*> processes;
};

#endif // IO_WAIT_QUEUE_H
