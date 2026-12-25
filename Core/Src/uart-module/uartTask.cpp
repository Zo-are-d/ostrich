#include "uartTask.hpp"
#include "uartTask_cmd.hpp"
#include <cstring>
#include <cstdint>
#include "blinkTask_cmd.hpp"
#include "comTask.hpp"

UartTask& UartTask::getInstance(){
    static UartTask taskobj;
    return taskobj;
};
Code UartTask::init_uart(std::uint32_t Pin_x, std::uint32_t Pin_y, GPIO_TypeDef  *GPIOx,USART_TypeDef  *Instance_p, std::uint8_t src_node_p, std::uint8_t src_port_p , std::uint8_t cmd_code_p, std::uint8_t dst_node_p, std::uint8_t dst_port_p, std::uint8_t tlm_code_p, std::uint32_t Alternate_p, PATH path){

    uartHandler* my_handler = new uartHandler();
    my_handler->handler_name = "uart/n";
    my_handler->path = path;
    my_handler->src_node = src_node_p;
    my_handler->dst_node = dst_node_p;
    my_handler->src_port = src_port_p;
    my_handler->dst_port = dst_port_p;
    my_handler->cmd_code = cmd_code_p;
    my_handler->tlm_code = tlm_code_p;

    //configure the GPIO pin for uart 
    GPIO_InitTypeDef pin_x_y ;
    pin_x_y.Pin   = Pin_x | Pin_y;
    pin_x_y.Mode  = GPIO_MODE_AF_PP;
    pin_x_y.Pull  = GPIO_PULLUP;
    pin_x_y.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
    pin_x_y.Alternate = Alternate_p;

    HAL_GPIO_Init( GPIOx, &pin_x_y );

    //init uart2
    my_handler->uartHalHandler.Instance = Instance_p;
    my_handler->uartHalHandler.Init.BaudRate = 115200;
    my_handler->uartHalHandler.Init.WordLength = UART_WORDLENGTH_8B;
    my_handler->uartHalHandler.Init.StopBits = UART_STOPBITS_1;
    my_handler->uartHalHandler.Init.Parity = UART_PARITY_NONE;
    my_handler->uartHalHandler.Init.Mode = UART_MODE_TX_RX;
    my_handler->uartHalHandler.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    my_handler->uartHalHandler.Init.OverSampling = UART_OVERSAMPLING_16;

    HAL_UART_Init(&my_handler->uartHalHandler);


    ///regester into out arry
    for (int i=0;i<( sizeof(handlear_arry)/sizeof(handlear_arry[0]) ) ;i++){
        if( handlear_arry[i] == nullptr ){
            handlear_arry[i]  = my_handler;
            break;
        }
    }

    return Code::OK;
}
Code UartTask::init() {
    ComTask::getInstance().addReciver(cmd_queue, tlm_queue, MY_PORT_NUM);
    
    //enable cloack for uart 2
    __HAL_RCC_USART2_CLK_ENABLE();
    init_uart(GPIO_PIN_2, GPIO_PIN_3, GPIOA, USART2, 0,0,0,0,0,0,GPIO_AF7_USART2,PATH::UART_2);
    
    return Code::OK;
};
Code UartTask::publichTlm() {
    return Code::OK;
};
Code UartTask::processTaskRotine() {

    for(uartHandler* handlear_iteam :  handlear_arry ){
        if( handlear_iteam != nullptr ){
            cmd_tlm tlm_packet {
            	.src_node = handlear_iteam->dst_node,
                .dst_node = handlear_iteam->src_node,
				.src_port = handlear_iteam->dst_port,
                .dst_port = handlear_iteam->src_port,
				.cmd_code = handlear_iteam->tlm_code,
                .tlm_code = handlear_iteam->cmd_code,
                .length = 0
            };
            RECEIVE_ONE_BYTE :
            if ( HAL_StatusTypeDef::HAL_OK == HAL_UART_Receive( &handlear_iteam->uartHalHandler, &tlm_packet.params[tlm_packet.length],1, 10) ) {
                tlm_packet.length++;
                goto RECEIVE_ONE_BYTE;
            }
            else if ( tlm_packet.length != 0 ){
               ComTask::getInstance().sendPacket( tlm_packet , 0);
            }
        }
    }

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
            SEND_ON_UART_CMD packet;
            memcpy( &packet, cmd_packet.params, cmd_packet.length );
            for ( uartHandler* handler : handlear_arry ) {
                if( (handler != nullptr) && ( handler->path == packet.uart_path) ) {
                    if ( HAL_StatusTypeDef::HAL_OK != HAL_UART_Transmit(&handler->uartHalHandler, &cmd_packet.params[0] , cmd_packet.length , 1000) ) {
                        return Code::ERROR;
                    }
                    else{
                    	break;
                    }
                }
            }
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
