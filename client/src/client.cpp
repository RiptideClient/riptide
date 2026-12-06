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

    net::HandshakePacket handshake_packet(net::ProtocolVersion::V47,
        HOSTNAME, net::DEFAULT_PORT);
    net::StatusRequestPacket status_request_packet;

    net::Socket socket;
    socket.connect(HOSTNAME, net::DEFAULT_PORT);
    utils::ok("connected to server {} on port {}", HOSTNAME, net::DEFAULT_PORT);

    socket.send(handshake_packet.serialize());
    utils::ok("sent handshake packet");
    socket.send(status_request_packet.serialize());
    utils::ok("sent status request packet");

    auto rsp_len = socket.read_varint();
    utils::info("response length = {}", rsp_len.v);
    auto rsp_id = socket.read_varint();
    utils::info("response id = {}", rsp_id.v);
    auto rsp_state = socket.read_varint();
    utils::info("response JSON string length = {}", rsp_state.v);
    auto rsp_json = socket.receive(rsp_len.v);
    utils::info("response JSON string = {}", std::string_view{
        reinterpret_cast<const char *>(rsp_json.data()),
        rsp_json.size()
    });

    utils::ok("disconnected from server");
}

} // namespace riptide::client