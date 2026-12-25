#pragma once

extern "C" {
    #include "stm32f446xx.h"
    #include "stm32f4xx_hal.h"
};

#include "baseTask.hpp"
#include "rtable.hpp"

class uartHandler{
public:
    char* handler_name;
    PATH path;
    UART_HandleTypeDef uartHalHandler;
    std::uint8_t src_node;
    std::uint8_t dst_node;
    std::uint8_t src_port;
    std::uint8_t dst_port;
    std::uint8_t cmd_code;
    std::uint8_t tlm_code;
};
class UartTask :public BaseTask{
public:

    uartHandler* handlear_arry[5] = {};
    static UartTask& getInstance();
    Code init() override;
    Code init_uart(std::uint32_t Pin_x,
        std::uint32_t Pin_y, GPIO_TypeDef  *GPIOx,USART_TypeDef  *Instance_p,
        std::uint8_t src_node_p, std::uint8_t src_port_p, std::uint8_t cmd_code_p ,
        std::uint8_t dst_node_p, std::uint8_t dst_port_p, std::uint8_t tlm_code_p , std::uint32_t Alternate_p ,PATH path );
    Code publichTlm() override;
    Code processTaskRotine() override;
    Code processCmd() override;    
    Code processTlm() override;
};
