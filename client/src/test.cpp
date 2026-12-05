#include <riptide/client/test.h>
#include <riptide/net/protocol.h>
#include <print>

void greet()
{
    std::println("Hello, world! Protocol version is {}.", riptide::net::PROTOCOL_VERSION);
}