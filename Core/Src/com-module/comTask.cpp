#include "comTask.hpp"
#include "rtable.hpp"
#include "cmd_tlm.hpp"




ComTask& ComTask::getInstance() {
    static ComTask task_obj;
    return task_obj; 
}
Code ComTask::init() {
    packetTank = xQueueCreate( static_cast<UBaseType_t>(15), static_cast<UBaseType_t>(sizeof(cmd_tlm)));
    return Code::OK;
}
Code ComTask::publichTlm() {
    return Code::OK;
}
Code ComTask::processTaskRotine() {
    cmd_tlm iteam;
    while( xQueueReceive( packetTank, &iteam, pdMS_TO_TICKS(0) ) != 0 ){
        xQueueSend( portToQueueMap[ static_cast<int>(iteam.dst_port) ] , static_cast<void*>(&iteam), pdMS_TO_TICKS(250));
    }
    return Code::OK;
}
Code ComTask::processCmd() {
    return Code::OK;
}
Code ComTask::processTlm() {
    return Code::OK;
}
Code ComTask::sendPacket(cmd_tlm iteam){
    xQueueSend( packetTank, static_cast<void*>(&iteam), pdMS_TO_TICKS(250));
    return Code::OK; 
}
Code ComTask::addReciver(QueueHandle_t queueHandler, std::uint8_t port){
    portToQueueMap[ static_cast<int>(port) ] = queueHandler; 
    return Code::OK;
}
