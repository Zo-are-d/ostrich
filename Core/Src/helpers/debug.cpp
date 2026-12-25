

#include  "debug.hpp"
#include "errorCode.hpp"

Code DEBUG_PRINT(char* string) {
    cmd_tlm packet;
    SEND_ON_UART_CMD data;
    data.uart_path = PATH::UART_2;
    packet.length = std::strlen(string) + 1 + sizeof( SEND_ON_UART_CMD::uart_path );
    memcpy( &data.data[0], string, packet.length );
    memcpy(packet.params, &data, sizeof(SEND_ON_UART_CMD));
    packet.dst_port = static_cast<std::uint8_t>( PORT::UART );
    packet.cmd_code = static_cast<std::uint8_t>(uartTask_cmd::SEND_ON_UART);
    ComTask::getInstance().sendPacket(packet, 1);
    return Code::OK;
}
