#include <riptide/net/socket.h>
#include <stdexcept>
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
        throw std::runtime_error("could not create socket");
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
        throw std::runtime_error("invalid address family");

    if (::connect(fd_, reinterpret_cast<sockaddr *>(&server), sizeof(server)) == -1)
        throw std::runtime_error("failed to bind socket");
}

void Socket::send(std::span<const unsigned char> buf)
{
    if (::send(fd_, buf.data(), buf.size(), 0) == -1)
        throw std::runtime_error("failed to send bytes");
}

std::vector<unsigned char> Socket::receive(std::size_t count)
{
    std::vector<unsigned char> buf;
    buf.resize(count);
    if (::recv(fd_, buf.data(), buf.size(), 0) == -1)
        throw std::runtime_error("could not receive bytes");
    return buf;
}

} // namespace riptide::net