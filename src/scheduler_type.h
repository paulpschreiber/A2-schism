#ifndef SCHEDULER_TYPE_H
#define SCHEDULER_TYPE_H

#include <string>

// The scheduling policies selected with -s.
enum class SchedulerType {
    FF, // First-Come-First-Served
    RR, // Round Robin (uses -q)
    SP, // Shortest Process Next
    SR, // Shortest Remaining Time
    HR, // Highest Response Ratio Next
    FB  // Feedback (uses -q, 1 or 2)
};

// Converts "FF", "RR", ... to a SchedulerType. Throws on an unknown name.
SchedulerType parseSchedulerType(const std::string& name);

// True for policies that use a time quantum (RR, FB).
bool usesQuantum(SchedulerType type);

// True for policies that can take a process off the CPU before it blocks or finishes (RR, SR, FB).
bool isPreemptive(SchedulerType type);

#endif // SCHEDULER_TYPE_H
