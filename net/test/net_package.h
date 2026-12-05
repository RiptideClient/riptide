#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include "example_module.h"

namespace riptide::net::test {

TARWI_PACKAGE(NetPackage) {
    TARWI_SET_NAME("net_package");

    ExampleModule example_module;

    TARWI_PACKAGE_MAIN()
    {
        TARWI_RUN_MODULE(example_module);

        TARWI_DISPLAY_RESULTS(
            example_module.successfull_tests,
            example_module.failed_tests,
            example_module.skipped_tests
        );
    }
};

} // namespace riptide::net::test
