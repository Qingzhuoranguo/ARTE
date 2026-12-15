#pragma once

#include <string_view>

class AAuth {
public:
    AAuth( std::string_view deviceID = DEVICE_ID_PATH,
        std::string_view path = ARTE_AUTH_PATH);

    void authenticate();

    ~AAuth();
private:
    AAuth(const AAuth&) = delete;
    AAuth& operator=(const AAuth&) = delete;
    
    struct Impl;
    Impl *m_impl;
};