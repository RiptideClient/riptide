#pragma once

#include <string>

namespace riptide::client {

class Client {
public:
    void run();

private:
    const std::string HOSTNAME_ = "127.0.0.1";

    bool playing_ = false;

    void display_server_status();
    void login();
};

} // namespace riptide::client