#pragma once
#include <cstdint>
#include "rtable.hpp"
#include "cmd_tlm.hpp"

class __attribute__((packed)) SEND_ON_UART_CMD{
public:
    PATH uart_path;
    std::uint8_t data[ MAX_PARAMS_SIZE_IN_CMD_TLM - sizeof( PATH::UART_1 ) ];
};


enum class uartTask_cmd{
    SEND_ON_UART
};