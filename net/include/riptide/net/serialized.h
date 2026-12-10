#pragma once

#include <riptide/net/types.h>
#include <vector>
#include <cstdint>

namespace riptide::net {

// Wrapper around a std::vector<std::uint8_t> which adds several operations
// for using packets easily.
class Serialized {
public:
    Serialized() = default;

    ~Serialized() = default;

    Serialized(const Serialized &) = default;
    Serialized(Serialized &&) = default;
    Serialized &operator =(const Serialized &) = default;
    Serialized &operator =(Serialized &&) = default;

    const auto &data() const {
        return data_;
    }

    void push_back(VarInt val);
    void push_back(const String &val);
    void push_back(std::uint16_t val);

private:
    std::vector<std::uint8_t> data_;
};

} // namespace riptide::net