#pragma once

#undef TARWI_FMT_STRING
#define TARWI_FMT_STRING "{}"

#undef TARWI_FMT_INTEGER
#define TARWI_FMT_INTEGER "{}"

#undef TARWI_OUTPUT
#define TARWI_OUTPUT(...) \
        do { \
                std::println(__VA_ARGS__); \
        } while (0)