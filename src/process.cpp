#include "process.h"

Process::Process(const std::string& name, int arrivalTime, int serviceTime)
    : name(name),
      arrivalTime(arrivalTime),
      serviceTime(serviceTime),
      remainingTime(serviceTime),
      nextIO(0),
      ioRemaining(0),
      startTime(-1),
      finishTime(-1),
      waitTime(0),
      lastReadyTime(arrivalTime),
      priorityLevel(0),
      sliceUsed(0) {
}

int Process::serviceCompleted() const {
    return serviceTime - remainingTime;
}

bool Process::needsIO() const {
    return nextIO < static_cast<int>(ioBursts.size()) &&
           serviceCompleted() == ioBursts[nextIO].start;
}

bool Process::isDone() const {
    return remainingTime <= 0;
}

int Process::turnaround() const {
    return finishTime - arrivalTime;
}

double Process::normalizedTurnaround() const {
    return static_cast<double>(turnaround()) / serviceTime;
}
