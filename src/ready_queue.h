#ifndef READY_QUEUE_H
#define READY_QUEUE_H

#include <deque>
#include <string>
#include <vector>

#include "process.h"
#include "scheduler_type.h"

// Processes waiting for the CPU. select() picks the next one according to the policy.
class ReadyQueue {
public:
    // levels is the number of feedback queues (FB); other policies use a single level.
    explicit ReadyQueue(SchedulerType type, int levels = 1);

    // Adds a process at the back of its queue (its priorityLevel for FB).
    void push(Process* process, int clock);

    // Removes and returns the next process to run, or nullptr if empty.
    //   FF:    earliest arrivalTime
    //   RR:    front of the queue
    //   SP:    shortest serviceTime
    //   SR:    shortest remainingTime
    //   HR:    highest (wait + service) / service
    //   FB:    front of the highest-priority non-empty level
    Process* select(int clock);

    // Peeks at the process select() would return, without removing it (SR preemption check).
    Process* peek(int clock) const;

    // Advances one cycle: every waiting process gets one more cycle of wait time.
    void tick();

    bool empty() const;
    std::size_t size() const;

    // Process names for verbose output, e.g. "{D, E, B}".
    std::string names() const;

private:
    SchedulerType type;
    std::vector<std::deque<Process*>> levels; // levels[0] is the only level unless FB

    double responseRatio(const Process* process, int clock) const; // HR
};

#endif // READY_QUEUE_H
