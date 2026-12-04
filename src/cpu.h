#ifndef CPU_H
#define CPU_H

#include "process.h"
#include "scheduler_type.h"

// Runs at most one process at a time and keeps the cycle clock.
class CPU {
public:
    // quantum is used only by RR and FB.
    CPU(SchedulerType type, int quantum);

    // Puts a process on the CPU and resets its time slice. Records startTime on its first run.
    void load(Process* process);

    // Takes the current process off the CPU and returns it (nullptr if idle).
    Process* unload();

    // Advances one cycle: the running process loses one cycle of remaining time
    // and uses one cycle of its time slice, then the clock increments.
    void tick();

    int clock() const;
    Process* current() const;

    bool isIdle() const;           // no process loaded
    bool isFinished() const;       // running process has no remaining time
    bool needsIO() const;          // running process has reached its next I/O burst
    bool quantumExpired() const;   // running process used its full slice (RR, FB)

    // Time slice for a process at the given priority level. RR ignores the level; FB may scale it.
    int quantumFor(int level) const;

private:
    SchedulerType type;
    int quantum;
    int cycle;
    Process* running;
};

#endif // CPU_H
