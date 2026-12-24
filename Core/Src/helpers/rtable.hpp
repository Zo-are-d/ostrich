
#pragma once

#include <cstdint>

enum class PATH{
    UART_1,
    UART_2
};

class rtable_obj{
public:
    std::uint8_t src_node;
    std::uint8_t dst_node;
    PATH path;
};

const uint8_t paths_count = 1;

extern rtable_obj rtable[paths_count];