#pragma once

#include <cstdint>
#include <string>
#include <riptide/net/types.h>

namespace riptide::net {

struct HandshakePacket {
    VarInt length;
    VarInt id;
    VarInt protocol;
    VarInt address_length;
    std::string address;
    std::uint16_t port;
    VarInt next_state;

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);
        push_back_varint(protocol, bytes);
        push_back_varint(address_length, bytes);

        for (const auto &ch : address)
            bytes.push_back(ch);

        bytes.push_back(port & 0xff);
        bytes.push_back((port >> 8) & 0xff);
        push_back_varint(next_state, bytes);

        return bytes;
    }
};

struct StatusRequestPacket {
    std::int32_t length;
    std::int32_t id;

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        push_back_varint(length, bytes);
        push_back_varint(id, bytes);

        return bytes;
    }
};

} // namespace riptide::net