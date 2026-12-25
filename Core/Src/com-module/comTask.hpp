#pragma once

#include "baseTask.hpp"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"



class ComTask:public BaseTask{
public:

    static ComTask& getInstance();
    Code init() override;
    Code publichTlm() override;
    Code processTaskRotine() override;
    Code processCmd() override;
    Code processTlm() override;

    QueueHandle_t cmd_packetTank ;
    QueueHandle_t tlm_packetTank ;
    QueueHandle_t portToCmdQueueMap[10];
    QueueHandle_t portToTlmQueueMap[10];
    Code sendPacket(cmd_tlm iteam, std::uint8_t cmd_tlm);
    Code addReciver(QueueHandle_t cmd_queueHandler, QueueHandle_t tlm_queueHandler, std::uint8_t recPort);
};


