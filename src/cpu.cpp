#include "cpu.h"

CPU::CPU(SchedulerType /*type*/, int /*quantum*/) {
}

void CPU::load(Process* /*process*/) {
}

Process* CPU::unload() {
    return nullptr;
}

void CPU::tick() {
}

int CPU::clock() const {
    return 0;
}

Process* CPU::current() const {
    return nullptr;
}

bool CPU::isIdle() const {
    return true;
}

bool CPU::isFinished() const {
    return false;
}

bool CPU::needsIO() const {
    return false;
}

bool CPU::quantumExpired() const {
    return false;
}

int CPU::quantumFor(int /*level*/) const {
    return 0;
}
