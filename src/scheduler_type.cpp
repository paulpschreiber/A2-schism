#include "scheduler_type.h"

SchedulerType parseSchedulerType(const std::string& /*name*/) {
    return SchedulerType::FF;
}

bool usesQuantum(SchedulerType /*type*/) {
    return false;
}

bool isPreemptive(SchedulerType /*type*/) {
    return false;
}
