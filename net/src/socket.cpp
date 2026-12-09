#include <riptide/net/socket.h>
#include <riptide/utils/error.h>
#include <riptide/utils/logging.h>
#include <string>
#include <sys/socket.h>
#include <unistd.h>
#include <netdb.h>
#include <arpa/inet.h>

namespace riptide::net {

namespace detail {

int create_socket()
{
    int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1)
        throw utils::RiptideException("could not create socket");
    return fd;
}

} // namespace detail

Socket::Socket()
    : fd_(detail::create_socket())
{}

Socket::~Socket()
{
    close(fd_);
}

void Socket::connect(const std::string &hostname, ServerPort port)
{
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    if (inet_pton(AF_INET, hostname.c_str(), &server.sin_addr) == -1)
        throw utils::RiptideException("invalid address family");

    if (::connect(fd_, reinterpret_cast<sockaddr *>(&server), sizeof(server)) == -1)
        throw utils::RiptideException("failed to bind socket");
}

void Socket::send(std::span<const std::uint8_t> buf)
{
    if (::send(fd_, buf.data(), buf.size(), 0) == -1)
        throw utils::RiptideException("failed to send bytes");
}

std::vector<std::uint8_t> Socket::receive(std::size_t count) const
{
    std::vector<std::uint8_t> buf(count);

    std::size_t got = 0;
    while (got < count) {
        auto result = ::recv(fd_, buf.data() + got, count - got, 0);
        if (result == 0)
            throw utils::RiptideException("connection closed by server");
        if (result == -1) {
            if (errno == EINTR)
                continue;
            throw utils::RiptideException("failed to read bytes");
        }

        got += static_cast<std::size_t>(result);
    }

    return buf;
}

Byte Socket::receive_byte() const
{
    Byte byte = 0;
    if (::recv(fd_, &byte, sizeof(byte), 0) == -1)
        throw utils::RiptideException("could not receive byte");
    return byte;
}

VarInt Socket::receive_varint() const
{
    const int SEGMENT_BITS = 0x7f;
    const int CONTINUE_BIT = 0x80;

    VarInt value = 0;
    int pos = 0;
    Byte curr_byte = 0;

    while (true) {
        curr_byte = receive_byte();
        value.v |= (curr_byte & SEGMENT_BITS) << pos;

        if ((curr_byte & CONTINUE_BIT) == 0)
            break;

        pos += 7;
        if (pos >= 32)
            throw utils::RiptideException("VarInt is too big");
    }

    return value;
}

VarLong Socket::receive_varlong() const
{
    const int SEGMENT_BITS = 0x7f;
    const int CONTINUE_BIT = 0x80;

    VarLong value = 0;
    int pos = 0;
    Byte curr_byte = 0;

    while (true) {
        curr_byte = receive_byte();
        value.v |= (static_cast<std::uint64_t>(curr_byte & SEGMENT_BITS)) << pos;

        if ((curr_byte & CONTINUE_BIT) == 0)
            break;

        pos += 7;
        if (pos >= 64)
            throw utils::RiptideException("VarLong is too big");
    }

    return value;
}

} // namespace riptide::net