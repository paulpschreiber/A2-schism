#ifndef FINISH_QUEUE_H
#define FINISH_QUEUE_H

#include <string>
#include <vector>

#include "process.h"

// Finished processes, in the order they completed. Produces output.csv.
class FinishQueue {
public:
    FinishQueue();

    // Adds a finished process and records its finishTime.
    void add(Process* process, int clock);

    double meanTurnaround() const;
    double meanNormalizedTurnaround() const;

    // Writes one line per process:
    //   "name", arrival, service, start, finish, turnaround, normalized turnaround (2 dp)
    // followed by the two means. Returns false if the file cannot be opened.
    bool writeCSV(const std::string& path) const;

    bool empty() const;
    std::size_t size() const;

private:
    std::vector<Process*> processes;
};

#endif // FINISH_QUEUE_H
