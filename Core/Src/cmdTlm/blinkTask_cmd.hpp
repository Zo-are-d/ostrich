#pragma once
#include <stdint.h>


enum class blinkTask_cmd {
    CHANGE_BLINK_TASK_PERIOD
};

class  __attribute__((packed)) CHANGE_BLINK_TASK_PERIOD_PKT{
public:
    std::uint16_t period;
};
