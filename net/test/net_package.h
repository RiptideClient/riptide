#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include "socket_module.h"
#include "packet_module.h"
#include "types_module.h"

namespace riptide::net::test {

TARWI_PACKAGE(NetPackage) {
    TARWI_SET_NAME("net_package");

    SocketModule socket_module;
    PacketModule packet_module;
    TypesModule types_module;

    TARWI_PACKAGE_MAIN()
    {
        TARWI_RUN_MODULE(socket_module);
        TARWI_RUN_MODULE(packet_module);
        TARWI_RUN_MODULE(types_module);

        TARWI_DISPLAY_RESULTS(
            socket_module.successfull_tests
            + packet_module.successfull_tests
            + types_module.successfull_tests,

            socket_module.failed_tests
            + packet_module.failed_tests
            + types_module.failed_tests,

            socket_module.skipped_tests
            + packet_module.skipped_tests
            + types_module.skipped_tests
        );
    }
};

} // namespace riptide::net::test
