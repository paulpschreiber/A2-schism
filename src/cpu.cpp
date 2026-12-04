#include "cpu.h"

CPU::CPU(SchedulerType type, int quantum)
    : type(type), quantum(quantum), cycle(0), running(nullptr) {
}

void CPU::load(Process* process) {
    running = process;
    if (running == nullptr) return;
    running->sliceUsed = 0;
    if (running->startTime < 0) running->startTime = cycle;
}

Process* CPU::unload() {
    Process* process = running;
    running = nullptr;
    return process;
}

void CPU::tick() {
    if (running != nullptr) {
        --running->remainingTime;
        ++running->sliceUsed;
    }
    ++cycle;
}

int CPU::clock() const {
    return cycle;
}

Process* CPU::current() const {
    return running;
}

bool CPU::isIdle() const {
    return running == nullptr;
}

bool CPU::isFinished() const {
    return running != nullptr && running->isDone();
}

bool CPU::needsIO() const {
    return running != nullptr && running->needsIO();
}

bool CPU::quantumExpired() const {
    if (running == nullptr || !usesQuantum(type)) return false;
    return running->sliceUsed >= quantumFor(running->priorityLevel);
}

int CPU::quantumFor(int level) const {
    // FB with -q 2 is the book's q = 2^i: each lower level doubles the slice.
    if (type == SchedulerType::FB && quantum == 2) return 1 << level;
    return quantum;
}
