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

    socket.send(handshake_packet.serialize());
    utils::ok("sent handshake packet");
    socket.send(status_request_packet.serialize());
    utils::ok("sent status request packet");

    auto response_packet = net::read_packet<net::ResponsePacket>(socket);

    utils::info("response length = {}", response_packet.length.v);
    utils::info("response id = {}", response_packet.id.v);
    utils::info("response JSON string length = {}", response_packet.json.length().v);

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

    socket.send(handshake_packet.serialize());
    utils::ok("sent handshake packet");
    socket.send(login_start_packet.serialize());
    utils::ok("sent login start packet");

    auto login_success_packet = net::read_packet<net::LoginSuccessPacket>(socket);

    utils::info("response length = {}", login_success_packet.length.v);
    utils::info("response id = {}", login_success_packet.id.v);
    utils::info("response uuid = {}", login_success_packet.uuid.data());
    utils::info("response username = {}", login_success_packet.username.data());
}

} // namespace riptide::client