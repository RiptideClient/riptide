#pragma once

#include <cstdint>
#include <riptide/net/types.h>

namespace riptide::net {

struct HandshakePacket {
    VarInt length;
    VarInt id;
    VarInt protocol;
    String address;
    UnsignedShort port;
    VarInt next_state;

    constexpr HandshakePacket(VarInt protocol, String address, UnsignedShort port)
        : protocol(protocol),
        address(address),
        port(port)
    {
        id = 0;
        next_state = 1;
        length = id.size() + protocol.size() + address.length().size()
            + address.length().v + sizeof(port) + next_state.size();
    }

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);
        push_back_varint(protocol, bytes);
        push_back_varint(address.length(), bytes);

        for (const auto &ch : address)
            bytes.push_back(ch);

        bytes.push_back(port & 0xff);
        bytes.push_back((port >> 8) & 0xff);
        push_back_varint(next_state, bytes);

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

} // namespace riptide::net