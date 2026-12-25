#include "comTask.hpp"
#include "rtable.hpp"
#include "cmd_tlm.hpp"




ComTask& ComTask::getInstance() {
    static ComTask task_obj;
    return task_obj; 
}
Code ComTask::init() {
    cmd_packetTank = xQueueCreate( static_cast<UBaseType_t>(15), static_cast<UBaseType_t>(sizeof(cmd_tlm)));
    tlm_packetTank = xQueueCreate( static_cast<UBaseType_t>(15), static_cast<UBaseType_t>(sizeof(cmd_tlm)));
    return Code::OK;
}
Code ComTask::publichTlm() {
    return Code::OK;
}
Code ComTask::processTaskRotine() {
    cmd_tlm iteam;
    while( xQueueReceive( cmd_packetTank, &iteam, pdMS_TO_TICKS(0) ) != 0 ){
        xQueueSend( portToCmdQueueMap[ static_cast<int>(iteam.dst_port) ] , static_cast<void*>(&iteam), pdMS_TO_TICKS(250));
    }
    while( xQueueReceive( tlm_packetTank, &iteam, pdMS_TO_TICKS(0) ) != 0 ){
        xQueueSend( portToTlmQueueMap[ static_cast<int>(iteam.dst_port) ] , static_cast<void*>(&iteam), pdMS_TO_TICKS(250));
    }
    return Code::OK;
}
Code ComTask::processCmd() {
    return Code::OK;
}
Code ComTask::processTlm() {
    return Code::OK;
}
Code ComTask::sendPacket(cmd_tlm iteam, std::uint8_t cmd_tlm){
    if (cmd_tlm) {
        xQueueSend( cmd_packetTank, static_cast<void*>(&iteam), pdMS_TO_TICKS(250));
    }
    else {
        xQueueSend( tlm_packetTank, static_cast<void*>(&iteam), pdMS_TO_TICKS(250));
    }
    return Code::OK; 
}
Code ComTask::addReciver(QueueHandle_t cmd_queueHandler, QueueHandle_t tlm_queueHandler, std::uint8_t port){
    portToCmdQueueMap[ static_cast<int>(port) ] = cmd_queueHandler;
    portToTlmQueueMap[ static_cast<int>(port) ] = tlm_queueHandler;
    return Code::OK;
}
