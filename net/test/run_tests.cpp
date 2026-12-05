#include "net_package.h"

#include <Tarwi.hpp>
#include <TarwiConfig.h>
#include "net_package.h"
#include <cstdlib>

int main()
{
    riptide::net::test::NetPackage net_package;
    TARWI_RUN_PACKAGE(net_package);
    return EXIT_SUCCESS;
}
