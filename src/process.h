#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>

// One I/O burst for a process, from a ", <start>, <duration>" line in the input.
//   start    - how many CPU cycles of service the process completes before the I/O begins
//   duration - how many cycles the I/O burst lasts
struct IOBurst {
    int start;
    int duration;
};

// A single process, moved between the queues and the CPU.
struct Process {
    std::string name;           // e.g. "A"
    int arrivalTime;            // cycle the process enters the Ready Queue
    int serviceTime;            // total CPU cycles needed (kept for output)
    int remainingTime;          // CPU cycles still needed

    std::vector<IOBurst> ioBursts;  // I/O bursts in the order they occur
    int nextIO;                     // index of the next I/O burst in ioBursts
    int ioRemaining;                // cycles left in the current I/O burst

    int startTime;              // first cycle on the CPU (-1 until it starts)
    int finishTime;             // cycle the process finished
    int waitTime;               // cycles spent in the Ready or I/O Wait queues

    int lastReadyTime;          // cycle it last entered the Ready Queue (HR, FB)
    int priorityLevel;          // current feedback queue level (FB)
    int sliceUsed;              // cycles used in the current time slice (RR, FB)

    Process(const std::string& name, int arrivalTime, int serviceTime);

    int serviceCompleted() const;       // serviceTime - remainingTime
    bool needsIO() const;               // true when the next I/O burst should start now
    bool isDone() const;                // remainingTime == 0

    int turnaround() const;             // finishTime - arrivalTime
    double normalizedTurnaround() const; // turnaround / serviceTime
};

#endif // PROCESS_H
