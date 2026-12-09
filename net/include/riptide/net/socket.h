#pragma once

#include <riptide/net/port.h>
#include <riptide/net/types.h>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <span>

namespace riptide::net {

class Socket {
public:
    Socket();
    ~Socket();

    Socket(const Socket &) = delete;
    Socket(Socket &&) noexcept = delete;
    Socket &operator =(const Socket &) = delete;
    Socket &operator =(Socket &&) noexcept = delete;

    void connect(const std::string &hostname, ServerPort port);
    void send(std::span<const std::uint8_t> buf);
    std::vector<std::uint8_t> receive(std::size_t count) const;
    Byte receive_byte() const;
    VarInt receive_varint() const;
    VarLong receive_varlong() const;

    int handle() const {
        return fd_;
    }

private:
    int fd_ = -1;
};

} // namespace riptide::net