extern "C"{
    #include "FreeRTOS.h"
    #include "task.h"
}

#include <cstdint>

/// @brief Increment an idle counter and reset it every 1 second ( max calluclated value using debuging with no task :- 1,740,000  )
/// @param void 
extern "C" void vApplicationIdleHook(void)
{
    static TickType_t lastRecodeedTick    =  xTaskGetTickCount();
    static uint32_t   funTriggeedCount    =  0; 

    TickType_t presentRecodeedTick = xTaskGetTickCount();
    funTriggeedCount++;

    if( (presentRecodeedTick - lastRecodeedTick) >= configTICK_RATE_HZ ){
        /// TODO: need to publich the funTriggeedCount before clearing 

        lastRecodeedTick    =  xTaskGetTickCount();
        funTriggeedCount    =  0;
    }
 
}