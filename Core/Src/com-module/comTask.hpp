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

    QueueHandle_t packetTank ;
    QueueHandle_t portToQueueMap[10];
    Code sendPacket(cmd_tlm iteam);
    Code addReciver(QueueHandle_t queueHandler,std::uint8_t recPort);
};


