#include <riptide/client/client.h>
#include <riptide/utils/logging.h>
#include <riptide/utils/error.h>
#include <exception>
#include <cstdlib>
#include <string.h>

int main()
{
    try {
        riptide::client::Client client;
        client.run();
    } catch (const riptide::utils::RiptideException &e) {
        if (!errno)
            riptide::utils::fatal("{}", e.what());
        else
            riptide::utils::fatal("{}: {}", e.what(), strerror(errno));
    } catch (const std::exception &e) {
        if (!errno)
            riptide::utils::fatal("internal error: {}", e.what());
        else
            riptide::utils::fatal("internal error: {}: {}", e.what(), strerror(errno));
    }

    return EXIT_SUCCESS;
}