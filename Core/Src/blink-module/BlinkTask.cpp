#include "BlinkTask.hpp"
#include "blinkTask_cmd.hpp"
#include "comTask.hpp"
#include "debug.hpp"

extern "C"{
    #include "stm32f446xx.h"
    #include "stm32f4xx_hal.h"
}


BlinkTask& BlinkTask::getInstance() {
    static BlinkTask task_obj;
    return task_obj;
}

Code BlinkTask::init() {
    ComTask::getInstance().addReciver(cmd_queue, tlm_queue, MY_PORT_NUM);

    // GPIOA5
    GPIO_InitTypeDef Pin_5{};

    Pin_5.Pin   = GPIO_PIN_5;
    Pin_5.Mode  = GPIO_MODE_OUTPUT_PP;
    Pin_5.Pull  = GPIO_NOPULL;
    Pin_5.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init( GPIOA, &Pin_5);
    return Code::OK;
}

Code BlinkTask::publichTlm() {
    return Code::OK;
}

Code BlinkTask::processTaskRotine() {
    // DEBUG_PRINT("did it bro");
    HAL_GPIO_TogglePin(GPIOA , GPIO_PIN_5);
    return Code::OK;
}

Code BlinkTask::processCmd() {
    cmd_tlm packet;
    if(  !xQueueReceive(cmd_queue, (void*)&packet, (TickType_t) 0 )  ){
        return Code::ERROR;
    }

    switch( static_cast<blinkTask_cmd>( packet.cmd_code ) ){
        case blinkTask_cmd::CHANGE_BLINK_TASK_PERIOD :{
            TASK_PERIOD_IN_MS =  ( reinterpret_cast<CHANGE_BLINK_TASK_PERIOD_PKT*>( &(packet.params) ) )->period;
        }
        default:{
            return Code::ERROR;
        }
    }
    return Code::OK;
}

Code BlinkTask::processTlm() {
    return Code::OK;
}
