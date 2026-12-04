#include "scheduler_type.h"

#include <stdexcept>

SchedulerType parseSchedulerType(const std::string& name) {
    if (name == "FF") return SchedulerType::FF;
    if (name == "RR") return SchedulerType::RR;
    if (name == "SP") return SchedulerType::SP;
    if (name == "SR") return SchedulerType::SR;
    if (name == "HR") return SchedulerType::HR;
    if (name == "FB") return SchedulerType::FB;
    throw std::invalid_argument("unknown scheduler '" + name + "'");
}

bool usesQuantum(SchedulerType type) {
    return type == SchedulerType::RR || type == SchedulerType::FB;
}

bool isPreemptive(SchedulerType type) {
    return type == SchedulerType::RR || type == SchedulerType::SR || type == SchedulerType::FB;
}
