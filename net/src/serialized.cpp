#include <riptide/net/serialized.h>

namespace riptide::net {

void Serialized::push_back(VarInt val)
{
    while (val >= 0x80) {
        data_.push_back(static_cast<std::uint8_t>((val & 0x7f) | 0x80));
        val.v >>= 7;
    }
    data_.push_back(static_cast<std::uint8_t>(val.v));
}

void Serialized::push_back(const String &val)
{
    push_back(val.length());
    for (const auto &ch : val)
        data_.push_back(ch);
}

void Serialized::push_back(std::uint16_t val)
{
    data_.push_back(val);
}

} // namespace riptide::net