#pragma once

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include <riptide/utils/logging.h>

namespace riptide::utils::test {

TARWI_MODULE(LoggingModule) {
    TARWI_SET_NAME("logging_module");

    TARWI_MODULE_MAIN() {
        // Call units
    }
};

} // namespace riptide::utils::test
