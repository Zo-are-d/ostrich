#pragma once

#include "baseTask.hpp"


class UartTask :public BaseTask{
public:

    static UartTask& getInstance();
    Code init() override;
    Code publichTlm() override;
    Code processTaskRotine() override;
    Code processCmd() override;    
    Code processTlm() override;
};
