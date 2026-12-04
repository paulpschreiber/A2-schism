#include "process.h"

Process::Process(const std::string& /*name*/, int /*arrivalTime*/, int /*serviceTime*/) {
}

int Process::serviceCompleted() const {
    return 0;
}

bool Process::needsIO() const {
    return false;
}

bool Process::isDone() const {
    return false;
}

int Process::turnaround() const {
    return 0;
}

double Process::normalizedTurnaround() const {
    return 0.0;
}
