#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include <riptide/net/types.h>

namespace riptide::net::test {

TARWI_MODULE(TypesModule) {
    TARWI_SET_NAME("types_module");

    TARWI_UNIT(unit_varint)
    {
        std::vector<std::uint8_t> bytes = {0xab, 0x9};

        const int SEGMENT_BITS = 0x7f;
        const int CONTINUE_BIT = 0x80;

        VarInt value = 0;
        int pos = 0;
        Byte curr_byte = 0;
        int i = 0;

        while (true) {
            if (i >= bytes.size())
                throw std::runtime_error("VarInt truncated");

            curr_byte = bytes[i++];
            value.v |= (curr_byte & SEGMENT_BITS) << pos;

            if ((curr_byte & CONTINUE_BIT) == 0)
                break;

            pos += 7;
            if (pos >= 32)
                throw std::runtime_error("VarInt is too big");
        }

        TARWI_EXPECT(value == 0x4ab);
    }

    TARWI_MODULE_MAIN()
    {
        TARWI_CALL_UNIT(unit_varint);
    }
};

} // namespace riptide::net::test