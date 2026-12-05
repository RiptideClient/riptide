#include <riptide/net/port.h>
#include <riptide/net/socket.h>
#include <print>
#include <exception>
#include <cstdlib>
#include <string.h>

int main()
{
    try {
        riptide::net::Socket socket;
        socket.connect("127.0.0.1", riptide::net::DEFAULT_PORT);
        auto bytes = socket.receive(255);
        std::println("received: {}", bytes.data());
    } catch (const std::exception &e) {
        if (!errno)
            std::println(stderr, "ERROR: {}", e.what());
        else
            std::println(stderr, "ERROR: {}: {}", e.what(),
                strerror(errno));
    }

    return EXIT_SUCCESS;
}