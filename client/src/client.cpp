#include <riptide/client/client.h>
#include <riptide/net/socket.h>
#include <riptide/net/port.h>
#include <riptide/utils/logging.h>
#include <string_view>

namespace riptide::client {

void Client::run()
{
    const std::string HOSTNAME = "127.0.0.1";

    // handshake packet
    // 0xf: packet length (VARINT)
    // 0x00: packet ID (0x00 = Handshake) (VARINT)
    // 0x2f: protocol version (47) (VARINT)
    // 0x09: length of the following string
    // 0x31 - 0x31: "127.0.0.1" (host)
    // 0x63dd: port (25565)
    // 0x01: next state (status) (VARINT)
    //
    // status request packet
    // 0x01: packet length (VARINT)
    // 0x00: packet ID (VARINT)
    const unsigned char handshake_packet[] = {
        0x0f, 0x00, 0x2f,
        0x09,
        0x31, 0x32, 0x37, 0x2e, 0x30, 0x2e, 0x30, 0x2e, 0x31,
        0x63, 0xdd,
        0x01,

        0x01, 0x00
    };

    net::Socket socket;
    socket.connect(HOSTNAME, net::DEFAULT_PORT);
    utils::ok("connected to server {} on port {}", HOSTNAME, net::DEFAULT_PORT);

    socket.send(handshake_packet);
    utils::ok("sent handshake packet");

    auto bytes = socket.receive(65535);
    utils::info("received: {}", std::string_view{
        reinterpret_cast<const char *>(bytes.data()), bytes.size()});

    utils::ok("disconnected from server");
}

} // namespace riptide::client