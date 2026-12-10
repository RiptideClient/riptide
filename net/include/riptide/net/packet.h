#pragma once

#include <cstdint>
#include <utility>
#include <type_traits>
#include <riptide/net/types.h>
#include <riptide/net/protocol.h>
#include <riptide/net/socket.h>
#include <riptide/utils/error.h>
#include <riptide/utils/logging.h>

namespace riptide::net {

enum class State {
    Handshake = 0,
    Status = 1,
    Login = 2
};

// Each packet has a serialize() method which returns a std::vector<std::uint8_t>.
// I don't know if this is the best way to design it however.

struct HandshakePacket {
    VarInt length;
    VarInt id;
    ProtocolVersion protocol;
    String address;
    UnsignedShort port;
    State next_state;

    constexpr HandshakePacket(ProtocolVersion protocol, String address,
        UnsignedShort port, State next_state)
    : protocol(protocol),
        address(address),
        port(port),
        next_state(next_state)
    {
        VarInt varint_protocol = std::to_underlying(protocol);
        VarInt next_state_vi = std::to_underlying(next_state);

        id = 0;
        length = id.size() + varint_protocol.size() + address.length().size()
            + address.length().v + sizeof(port) + next_state_vi.size();
    }

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);
        push_back_varint(std::to_underlying(protocol), bytes);

        push_back_varint(address.length(), bytes);
        for (const auto &ch : address)
            bytes.push_back(ch);

        bytes.push_back(port & 0xff);
        bytes.push_back((port >> 8) & 0xff);
        push_back_varint(std::to_underlying(next_state), bytes);

        return bytes;
    }
};

struct StatusRequestPacket {
    VarInt length;
    VarInt id;

    constexpr StatusRequestPacket()
        : id(0)
    {
        length = id.size();
    }

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);

        return bytes;
    }
};

struct LoginStartPacket {
    VarInt length;
    VarInt id;
    String username;

    constexpr LoginStartPacket(const std::string &name)
        : username(name)
    {
        id = 0;
        length = id.size() + username.length().size() + username.length().v;
    }

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);

        push_back_varint(username.length(), bytes);
        for (const auto &ch : username)
            bytes.push_back(ch);

        return bytes;
    }
};

struct KeepAliveClientPacket {
    VarInt length;
    VarInt id;
    VarInt rid;

    constexpr KeepAliveClientPacket(VarInt rid)
        : id(0), rid(rid)
    {
        length = id.size() + rid.size();
    }

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);
        push_back_varint(rid, bytes);

        return bytes;
    }
};

// The packets below are sent by the server

struct ResponsePacket {
    VarInt length;
    VarInt id;
    String json;
};

struct LoginSuccessPacket {
    VarInt length;
    VarInt id;
    String uuid;
    String username;
};

struct KeepAliveServerPacket {
    VarInt length;
    VarInt id;
    VarInt keepalive_id;
};

struct DisconnectPacket {
    VarInt length;
    VarInt id;
    String reason;
};

template<typename T>
concept ClientboundPacket = std::is_same_v<T, ResponsePacket>
    || std::is_same_v<T, LoginSuccessPacket>
    || std::is_same_v<T, DisconnectPacket>;

template<typename T>
concept ServerboundPacket = std::is_same_v<T, HandshakePacket>
    || std::is_same_v<T, StatusRequestPacket>
    || std::is_same_v<T, LoginStartPacket>;

template<typename T>
concept Packet = ClientboundPacket<T> || ClientboundPacket<T>;

template<ClientboundPacket T>
T read_packet(const Socket &socket)
{
    if constexpr (std::is_same_v<T, ResponsePacket>) {
        return {
            socket.receive_varint(),
            socket.receive_varint(),
            socket.receive(static_cast<std::size_t>(socket.receive_varint().v))
        };
    } else if constexpr (std::is_same_v<T, LoginSuccessPacket>) {
        return {
            socket.receive_varint(),
            socket.receive_varint(),
            socket.receive(static_cast<std::size_t>(socket.receive_varint().v)),
            socket.receive(static_cast<std::size_t>(socket.receive_varint().v))
        };
    } else if constexpr (std::is_same_v<T, DisconnectPacket>) {
        return {
            socket.receive_varint(),
            socket.receive_varint(),
            socket.receive(static_cast<std::size_t>(socket.receive_varint().v))
        };
    } else {
        throw utils::RiptideException("received unsupported packet");
    }
}

} // namespace riptide::net