#pragma once
#include <string_view>

class AAuth {
public:
    AAuth( std::string_view deviceIDPath, 
        std::string_view licensePath,
        std::string_view secretPath);    

    ~AAuth(); 
    int authenticate();


private:
        
    AAuth(const AAuth&) = delete;
    AAuth& operator=(const AAuth&) = delete;

    struct Impl;
    Impl *m_impl;
};