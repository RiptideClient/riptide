#pragma once

#include <string>

namespace riptide::client {

class Client {
public:
    void run();

private:
    const std::string HOSTNAME_ = "127.0.0.1";

    void display_server_status();
    void login();
};

} // namespace riptide::client