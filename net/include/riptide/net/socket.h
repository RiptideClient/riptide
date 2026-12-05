#pragma once

#include <cstddef>
#include <riptide/net/port.h>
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
    void send(std::span<const unsigned char> buf);
    std::vector<unsigned char> receive(std::size_t count);

    int handle() const {
        return fd_;
    }

private:
    int fd_ = -1;
};

} // namespace riptide::net