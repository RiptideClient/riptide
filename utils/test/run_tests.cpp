#include "utils_package.h"

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include "utils_package.h"
#include <cstdlib>

int main()
{
    riptide::utils::test::UtilsPackage utils_package;
    TARWI_RUN_PACKAGE(utils_package);
    return EXIT_SUCCESS;
}
