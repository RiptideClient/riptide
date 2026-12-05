#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include <riptide/net/packet.h>
#include <riptide/net/port.h>

namespace riptide::net::test {

TARWI_MODULE(PacketModule) {
    TARWI_SET_NAME("packet_module");

    TARWI_UNIT(unit_serialize)
    {
        HandshakePacket handshake_packet = {
            .length = 15,
            .id = 0,
            .protocol = 47,
            .address_length = 9,
            .address = "127.0.0.1",
            .port = DEFAULT_PORT,
            .next_state = 1
        };

        std::vector<std::uint8_t> expected = {
            15, 0, 47, 9, '1', '2', '7', '.', '0', '.', '0', '.', '1', 0xdd, 0x63, 1
        };

        TARWI_EXPECT(handshake_packet.serialize() == expected);
    }

    TARWI_MODULE_MAIN()
    {
        TARWI_CALL_UNIT(unit_serialize);
    }
};

} // namespace riptide::net::test