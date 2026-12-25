

#include  "debug.hpp"
#include "errorCode.hpp"

Code DEBUG_PRINT(char* string) {
    if (string == nullptr)
        return Code::ERROR;

    char* debug_str = "DEBUG : ";
    char temp[ std::strlen(debug_str) +  std::strlen(string) + std::strlen("\n") ];
    memcpy(&temp[0], debug_str, std::strlen(debug_str));
    memcpy(&temp[std::strlen(debug_str)], string, std::strlen(string));
    memcpy(&temp[ std::strlen(debug_str)+std::strlen(string) ], "\n"  , std::strlen("\n"));

    cmd_tlm packet;
    SEND_ON_UART_CMD data;
    data.uart_path = PATH::UART_2;
    packet.length = sizeof(temp) + sizeof( SEND_ON_UART_CMD::uart_path );
    memcpy( &data.data[0], &temp[0], packet.length );
    memcpy(packet.params, &data, sizeof(SEND_ON_UART_CMD));
    packet.dst_port = static_cast<std::uint8_t>( PORT::UART );
    packet.cmd_code = static_cast<std::uint8_t>(uartTask_cmd::SEND_ON_UART);
    ComTask::getInstance().sendPacket(packet, 1);
    return Code::OK;
}
