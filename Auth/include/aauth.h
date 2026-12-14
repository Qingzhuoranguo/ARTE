#pragma once

#include <string_view>

class AAuth {
public:
    static AAuth& instance( 
        std::string_view path = "" );

    int authenticate();

    ~AAuth();
private:
    AAuth();

    AAuth(const AAuth&) = delete;
    AAuth& operator=(const AAuth&) = delete;

    AAuth(AAuth&&) = delete;
    AAuth& operator=(AAuth&&) = delete;

    struct Impl;
    Impl *m_impl;
};