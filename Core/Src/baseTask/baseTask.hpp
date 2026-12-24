#pragma once

#include "errorCode.hpp"
#include <cstdint>
#include "cmd_tlm.hpp"
#include "port.hpp"

extern "C"{
    #include "FreeRTOS.h"
    #include "task.h"
    #include "queue.h"
}



class BaseTask{
public:
    std::uint8_t   MY_PORT_NUM                       = 0;
    std::uint8_t   MAX_CMD_COUNT                     = 0;
    std::uint16_t  TASK_PERIOD_IN_MS                 = 500;
    UBaseType_t    CMD_TLM_QUEUE_LENGTH              = 5;
    UBaseType_t    CMD_TLM_QUEUE_ITEM_LENGTH         = sizeof(cmd_tlm);


    QueueHandle_t cmd_queue = xQueueCreate( CMD_TLM_QUEUE_LENGTH, CMD_TLM_QUEUE_ITEM_LENGTH );
    QueueHandle_t tlm_queue = xQueueCreate( CMD_TLM_QUEUE_LENGTH, CMD_TLM_QUEUE_ITEM_LENGTH );

    BaseTask()     = default;
    ~BaseTask()    = default;

    // static BaseTask& getInstance() ;
    virtual Code init() = 0;
    virtual Code publichTlm() = 0;
    virtual Code processTaskRotine() = 0;
    virtual Code processCmd() = 0;
    virtual Code processTlm() = 0;
    void task(PORT port){
        MY_PORT_NUM = static_cast<std::uint8_t>(port);
        init();
        TickType_t previousWakeTime = xTaskGetTickCount();
        while(1){
            vTaskDelayUntil(&previousWakeTime, pdMS_TO_TICKS(TASK_PERIOD_IN_MS) );

            while( uxQueueMessagesWaiting( cmd_queue ) ){
                processCmd();
            }
            while( uxQueueMessagesWaiting( cmd_queue ) ){
                processTlm();
            }
            
            processTaskRotine();
        }
    }
};
