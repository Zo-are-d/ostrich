#pragma once

#include "baseTask.hpp"

class BlinkTask: public BaseTask{
public:

    BlinkTask() {
        TASK_PERIOD_IN_MS = 500;
    }
    static BlinkTask& getInstance() ;
    Code init() override;             
    Code publichTlm() override;       
    Code processTaskRotine() override;
    Code processCmd() override;  
    Code processTlm() override;
};  
