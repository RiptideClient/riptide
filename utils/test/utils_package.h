#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include "logging_module.h"

namespace riptide::utils::test {

TARWI_PACKAGE(UtilsPackage) {
    TARWI_SET_NAME("utils_package");

    LoggingModule logging_module;

    TARWI_PACKAGE_MAIN()
    {
        TARWI_RUN_MODULE(logging_module);

        TARWI_DISPLAY_RESULTS(
            logging_module.successfull_tests,
            logging_module.failed_tests,
            logging_module.skipped_tests
        );
    }
};

} // namespace riptide::utils::test
