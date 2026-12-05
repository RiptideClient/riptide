#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include <riptide/net/socket.h>

namespace riptide::net::test {

TARWI_MODULE(SocketModule) {
    TARWI_SET_NAME("socket_module");

    TARWI_UNIT(unit_raii)
    {
        riptide::net::Socket socket;
        TARWI_EXPECT(socket.handle() != -1);
    }

    TARWI_MODULE_MAIN()
    {
        TARWI_CALL_UNIT(unit_raii);
    }
};

} // namespace riptide::net::test
