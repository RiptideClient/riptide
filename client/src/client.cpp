#include <riptide/client/client.h>
#include <riptide/net/socket.h>
#include <riptide/net/port.h>
#include <riptide/net/packet.h>
#include <riptide/utils/logging.h>
#include <string_view>

namespace riptide::client {

void Client::run()
{
    const std::string HOSTNAME = "127.0.0.1";

    net::HandshakePacket handshake_packet = {
        .length = 15,
        .id = 0,
        .protocol = 47,
        .address_length = HOSTNAME.length(),
        .address = HOSTNAME,
        .port = net::DEFAULT_PORT,
        .next_state = 1
    };

    net::StatusRequestPacket status_request_packet = {
        .length = 1,
        .id = 0
    };

    net::Socket socket;
    socket.connect(HOSTNAME, net::DEFAULT_PORT);
    utils::ok("connected to server {} on port {}", HOSTNAME, net::DEFAULT_PORT);

    socket.send(handshake_packet.serialize());
    utils::ok("sent handshake packet");
    socket.send(status_request_packet.serialize());
    utils::ok("sent status request packet");

    auto bytes = socket.receive(65535);
    utils::info("received: {}", std::string_view{
        reinterpret_cast<const char *>(bytes.data()),
        bytes.size()
    });

    utils::ok("disconnected from server");
}

} // namespace riptide::client