#pragma once

#include <cstdint>
#include <string>

namespace riptide::net {

// packet length (VARINT)
// packet ID (0x00 = Handshake) (VARINT)
// protocol version (VARINT)
// length of the following string
// host
// port25565
// next state (VARINT)
struct HandshakePacket {
    std::int32_t length;
    std::int32_t id;
    std::int32_t protocol;
    std::int32_t address_length;
    std::string address;
    std::uint16_t port;
    std::int32_t next_state;

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        bytes.push_back(static_cast<std::uint8_t>(length));
        bytes.push_back(static_cast<std::uint8_t>(id));
        bytes.push_back(static_cast<std::uint8_t>(protocol));
        bytes.push_back(static_cast<std::uint8_t>(address_length));

        for (const auto &ch : address)
            bytes.push_back(ch);

        bytes.push_back(port & 0xff);
        bytes.push_back((port >> 8) & 0xff);
        bytes.push_back(next_state);

        return bytes;
    }
};

struct StatusRequestPacket {
    std::int32_t length;
    std::int32_t id;

    constexpr std::vector<std::uint8_t> serialize() const
    {
        std::vector<std::uint8_t> bytes;

        bytes.push_back(static_cast<std::uint8_t>(length));
        bytes.push_back(static_cast<std::uint8_t>(id));

        return bytes;
    }
};

} // namespace riptide::net