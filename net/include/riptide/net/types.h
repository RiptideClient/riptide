#pragma once

#include <cstdint>
#include <bit>

namespace riptide::net {

using Boolean = bool;
using Byte = std::int8_t;
using UnsignedByte = std::uint8_t;
using Short = std::int16_t;
using UnsignedShort = std::uint16_t;
using Int = std::int32_t;
using Long = std::int64_t;
using Float = float;
using Double = double;

inline constexpr Boolean TRUE = 0x01;
inline constexpr Boolean FALSE = 0x00;

// A signed 32-bit variable-length integer
struct VarInt {
    std::int32_t v = 0;

    constexpr VarInt() = default;

    constexpr VarInt(std::int32_t value)
        : v(value)
    {}

    constexpr bool operator ==(VarInt other) const
    {
        return v == other.v;
    }

    constexpr bool operator !=(VarInt other) const
    {
        return v != other.v;
    }

    constexpr bool operator <(VarInt other) const
    {
        return v < other.v;
    }

    constexpr bool operator >(VarInt other) const
    {
        return v > other.v;
    }

    constexpr bool operator <=(VarInt other) const
    {
        return v <= other.v;
    }

    constexpr bool operator >=(VarInt other) const
    {
        return v >= other.v;
    }

    constexpr VarInt operator +(VarInt other) const
    {
        return v + other.v;
    }

    constexpr VarInt operator -(VarInt other) const
    {
        return v - other.v;
    }

    constexpr VarInt operator *(VarInt other) const
    {
        return v * other.v;
    }

    constexpr VarInt operator /(VarInt other) const
    {
        if (other.v == 0)
            throw std::runtime_error("VarInt divided by zero");
        return v / other.v;
    }

    constexpr std::int8_t operator &(std::int8_t other) const
    {
        return v & other;
    }

    constexpr std::int8_t operator |(std::int8_t other) const
    {
        return v | other;
    }

    constexpr VarInt operator >>=(std::int8_t other)
    {
        return v >>= other;
    }

    // Size of the encoded value
    constexpr std::size_t size() const noexcept
    {
        const auto v2 = static_cast<std::uint32_t>(v);
        const int bits = std::bit_width(v | 1u);
        return static_cast<std::size_t>((bits + 6) / 7);
    }
};

// A signed 64-bit variable-length integer
struct VarLong {
    std::int64_t v = 0;

    constexpr VarLong() = default;

    constexpr VarLong(std::int64_t value)
        : v(value)
    {}

    constexpr bool operator ==(VarLong other) const
    {
        return v == other.v;
    }

    constexpr bool operator !=(VarLong other) const
    {
        return v != other.v;
    }

    constexpr bool operator <(VarLong other) const
    {
        return v < other.v;
    }

    constexpr bool operator >(VarLong other) const
    {
        return v > other.v;
    }

    constexpr bool operator <=(VarLong other) const
    {
        return v <= other.v;
    }

    constexpr bool operator >=(VarLong other) const
    {
        return v >= other.v;
    }

    constexpr VarLong operator +(VarLong other) const
    {
        return v + other.v;
    }

    constexpr VarLong operator -(VarLong other) const
    {
        return v - other.v;
    }

    constexpr VarLong operator *(VarLong other) const
    {
        return v * other.v;
    }

    constexpr VarLong operator /(VarLong other) const
    {
        if (other.v == 0)
            throw std::runtime_error("VarLong divided by zero");
        return v / other.v;
    }

    constexpr std::int8_t operator &(std::int8_t other) const
    {
        return v & other;
    }

    constexpr std::int8_t operator |(std::int8_t other) const
    {
        return v | other;
    }

    constexpr VarLong operator >>=(std::int8_t other)
    {
        return v >>= other;
    }

    // Size of the encoded value
    constexpr std::size_t size() const noexcept
    {
        const auto v2 = static_cast<std::uint64_t>(v);
        const int bits = std::bit_width(v | 1ul);
        return static_cast<std::size_t>((bits + 6) / 7);
    }
};

// A string, prefixed by its length.
class String {
public:
    constexpr String() = default;

    constexpr String(const char *str)
        : str_(str), length_(strlen(str))
    {}

    constexpr String(const std::string &str)
        : str_(str), length_(str.length())
    {}

    constexpr String(const std::vector<std::uint8_t> &vec)
        : length_(vec.size() - 1)
    {
        for (auto &ch : vec)
            str_ += ch;
    }

    constexpr VarInt length() const {
        return length_;
    }

    constexpr const std::string &data() const {
        return str_;
    }

    constexpr auto begin() const {
        return str_.begin();
    }

    constexpr auto end() const {
        return str_.end();
    }

private:
    std::string str_{};
    VarInt length_{};
};

// Helper that pushes back a VarInt into a std::vector<std::uint8_t>
void push_back_varint(VarInt value, std::vector<std::uint8_t> &vector);

// Helper that pushes back a VarLong into a std::vector<std::uint8_t>
void push_back_varlong(VarLong value, std::vector<std::uint8_t> &vector);

VarInt read_varint(const std::vector<uint8_t> &buf, size_t &offset);
String read_string(const std::vector<std::uint8_t> &buf, size_t &offset);

} // namespace riptide::net