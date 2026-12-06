#include <riptide/utils/error.h>

namespace riptide::utils {

RiptideException::RiptideException(const char *msg)
    : msg_(msg)
{}

const char *RiptideException::what() const noexcept
{
    return msg_.c_str();
}

} // namespace riptide::utils