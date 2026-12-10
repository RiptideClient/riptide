#include <riptide/client/client.h>
#include <riptide/net/socket.h>
#include <riptide/net/port.h>
#include <riptide/net/packet.h>
#include <riptide/utils/logging.h>
#include <json.hpp>

namespace riptide::client {

void Client::run()
{
    display_server_status();
    login();
}

void Client::display_server_status()
{
    net::Socket socket;
    socket.connect(HOSTNAME_, net::DEFAULT_PORT);
    utils::ok("connected to server {} on port {}", HOSTNAME_, net::DEFAULT_PORT);

    net::HandshakePacket handshake_packet(net::ProtocolVersion::V47,
        HOSTNAME_, net::DEFAULT_PORT, net::State::Status);
    net::StatusRequestPacket status_request_packet;

    socket.send(net::serialize_packet(handshake_packet).data());
    utils::ok("sent handshake packet");
    socket.send(net::serialize_packet(status_request_packet).data());
    utils::ok("sent status request packet");

    auto response_packet = net::read_packet<net::ResponsePacket>(socket);

    nlohmann::json data = nlohmann::json::parse(response_packet.json);
    utils::info("server info:\n"
        "Description: {}\n"
        "Max players: {}\n"
        "Online players: {}\n"
        "Minecraft version: {}\n"
        "Protocol version: {}"
    , std::string{data["description"]},
    int{data["players"]["max"]},
    int{data["players"]["online"]},
    std::string{data["version"]["name"]},
    int{data["version"]["protocol"]});

    utils::ok("disconnected from server");
}

void Client::login()
{
    net::Socket socket;
    socket.connect(HOSTNAME_, net::DEFAULT_PORT);
    utils::ok("connected to server {} on port {}", HOSTNAME_, net::DEFAULT_PORT);

    net::HandshakePacket handshake_packet(net::ProtocolVersion::V47,
        HOSTNAME_, net::DEFAULT_PORT, net::State::Login);
    net::LoginStartPacket login_start_packet("Steve");

    socket.send(net::serialize_packet(handshake_packet).data());
    utils::ok("sent handshake packet");
    socket.send(net::serialize_packet(login_start_packet).data());
    utils::ok("sent login start packet");

    auto login_success_packet = net::read_packet<net::LoginSuccessPacket>(socket);

    utils::ok("logged in as {} with UUID {}", login_success_packet.username.data(),
        login_success_packet.uuid.data());

    playing_ = true;
    while (playing_) {
        auto packet_length = socket.receive_varint();
        auto payload = socket.receive(packet_length.v);
        std::size_t offset = 0;
        auto packet_id = net::read_varint(payload, offset);

        switch (packet_id.v) {
        case 0x00: {
            net::KeepAliveClientPacket keepalive_packet(net::read_varint(payload, offset));
            socket.send(net::serialize_packet(keepalive_packet).data());
            break;
        }
        case 0x40: {
            net::DisconnectPacket disconnect_packet;
            disconnect_packet.length = packet_length;
            disconnect_packet.id = packet_id;
            disconnect_packet.reason = net::read_string(payload, offset);
            utils::info("disconnected by server because: {}", disconnect_packet.reason.data());
            playing_ = false;
            break;
        }
        default:
            break;
        }
    }

    utils::ok("disconnected from server");
}

} // namespace riptide::client