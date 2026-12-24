#pragma once

#include <cstdint>


const int MAX_PARAMS_SIZE_IN_CMD_TLM  = 300 ;

class __attribute__((packed)) cmd_tlm{
public:
    std::uint8_t src_node;
    std::uint8_t dst_node;
    std::uint8_t src_port;
    std::uint8_t dst_port;
    std::uint8_t cmd_code;
    std::uint8_t tlm_code;
    std::uint16_t length;
    std::uint8_t params[MAX_PARAMS_SIZE_IN_CMD_TLM];
};