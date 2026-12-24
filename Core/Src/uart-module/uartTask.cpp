extern "C" {
    #include "stm32f446xx.h"
    #include "stm32f4xx_hal.h"
};
#include "uartTask.hpp"
#include "uartTask_cmd.hpp"
#include <cstring>
#include <cstdint>
#include "blinkTask_cmd.hpp"
#include "comTask.hpp"


UART_HandleTypeDef huart2;

UartTask& UartTask::getInstance(){
    static UartTask taskobj;
    return taskobj;
};
Code UartTask::init() {
    ComTask::getInstance().addReciver(cmd_queue, MY_PORT_NUM);
    
    //configure the GPIO pin for uart 
    GPIO_InitTypeDef pin_2_3 ;
    pin_2_3.Pin   = GPIO_PIN_2 | GPIO_PIN_3;
    pin_2_3.Mode  = GPIO_MODE_AF_PP;
    pin_2_3.Pull  = GPIO_PULLUP;
    pin_2_3.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    pin_2_3.Alternate = GPIO_AF7_USART2;

    HAL_GPIO_Init( GPIOA, &pin_2_3 );
    
    //enable cloack for uart 2
    __HAL_RCC_USART2_CLK_ENABLE();

    //init uart2
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;

    HAL_UART_Init(&huart2);
    
    return Code::OK;
};
Code UartTask::publichTlm() {
    return Code::OK;
};
Code UartTask::processTaskRotine() {
   return Code::OK;
};
Code UartTask::processCmd() {

    /// Take out the cmd and process it 
    cmd_tlm cmd_packet ; 
    if(  !xQueueReceive(cmd_queue, (void*)&cmd_packet, (TickType_t) 0 )  ){
        return Code::ERROR;
    }

    switch( static_cast<uartTask_cmd>( cmd_packet.cmd_code ) ){

        case uartTask_cmd::SEND_ON_UART:{
            break;
        }
        default :{
            return Code::ERROR;
        }
    }



    return Code::OK;
};    

Code UartTask::processTlm() {
    return Code::OK;
}
