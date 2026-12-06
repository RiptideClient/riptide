#include <riptide/net/types.h>

namespace riptide::net {

void push_back_varint(VarInt value, std::vector<std::uint8_t> &vec)
{
    while (value >= 0x80) {
        vec.push_back(static_cast<std::uint8_t>((value & 0x7f) | 0x80));
        value >>= 7;
    }
    vec.push_back(static_cast<std::uint8_t>(value.v));
}

} // namespace riptide::net