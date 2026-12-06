#pragma once

#include <exception>

namespace riptide::utils {

class RiptideException : public std::exception {
public:
    RiptideException(const char *msg);

    const char *what() const noexcept override;

private:
    std::string msg_;
};

} // namespace riptide::utils