#include <riptide/net/types.h>
#include <riptide/utils/error.h>

namespace riptide::net {

void push_back_varint(VarInt value, std::vector<std::uint8_t> &vec)
{
    while (value >= 0x80) {
        vec.push_back(static_cast<std::uint8_t>((value & 0x7f) | 0x80));
        value >>= 7;
    }
    vec.push_back(static_cast<std::uint8_t>(value.v));
}

void push_back_varlong(VarLong value, std::vector<std::uint8_t> &vec)
{
    while (value >= 0x80) {
        vec.push_back(static_cast<std::uint8_t>((value & 0x7f) | 0x80));
        value >>= 7;
    }
    vec.push_back(static_cast<std::uint8_t>(value.v));
}

VarInt read_varint(const std::vector<uint8_t> &buf, size_t &offset)
{
    const int SEGMENT_BITS = 0x7f;
    const int CONTINUE_BIT = 0x80;

    VarInt value = 0;
    int pos = 0;

    while (true) {
        if (offset >= buf.size())
            throw utils::RiptideException("VarInt truncated");

        uint8_t curr_byte = buf[offset++];
        value.v |= (curr_byte & SEGMENT_BITS) << pos;

        if ((curr_byte & CONTINUE_BIT) == 0)
            break;

        pos += 7;
        if (pos >= 32)
            throw utils::RiptideException("VarInt is too big");
    }

    return value;
}

String read_string(const std::vector<std::uint8_t> &buf, size_t &offset)
{
    auto length = read_varint(buf, offset);
    auto len = static_cast<std::size_t>(length.v);
    if (len > buf.size() - offset)
        throw utils::RiptideException("String truncated");

    std::string str(reinterpret_cast<const char *>(buf.data() + offset), len);
    offset += len;

    return {str};
}

} // namespace riptide::net