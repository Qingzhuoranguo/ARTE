#include "aauth.h"

#include <stdexcept>
#include <vector>
#include <random>
#include <thread>
#include <fstream>


#include <string>
#include <cstdint>

std::string encrypt(const std::string& input, const std::string& key);
std::string decrypt(const std::string& input, const std::string& key);

struct AAuth::Impl {
    std::string deviceIDPath;
    std::string licensePath;

    std::vector<std::string> coverErrorList = {
        "symbol lookup error: /usr/lib/libtransport.so: undefined symbol: transport_create_channel",
        "relocation error: /usr/lib/libframework.so: symbol framework_initialize, version FRAMEWORK_3.1 not defined in file libframework.so",
        "error while loading shared libraries: libdrivers.so: cannot open shared object file: No such file or directory",
        "symbol lookup error: /usr/lib/libplatform.so: undefined symbol: platform_create_context",
        "symbol lookup error: /usr/lib/libruntime.so: undefined symbol: runtime_initialize",
        "symbol lookup error: /usr/lib/libdevice.so: undefined symbol: device_open_handle",
        "symbol lookup error: /usr/lib/libnetwork.so: undefined symbol: network_create_session"
    };

    void throwCoverError() {
        static std::random_device rd;
        throw std::runtime_error( coverErrorList[rd() % coverErrorList.size()] );
    }
};

AAuth::AAuth( std::string_view deviceIDPath, std::string_view licensePath ){
    m_impl = new Impl{};
    m_impl->deviceIDPath = std::string(deviceIDPath);
    m_impl->licensePath = std::string(licensePath);
}

AAuth::~AAuth() {
    delete m_impl;
}

int AAuth::authenticate() {
    static int result = 0;
    if (result != 0) return 0;
    
    // read license file
    std::string license = []() {
        std::ifstream file(m_impl->licensePath);
        std::string s;
        if (!file || !std::getline(file, s) || s.empty()){
            return "";
        }
        return s;
    }();
    
    if (license.empty()){
        m_impl->throwCoverError();
    }

    // read device id 
    std::ifstream deviceFile(m_impl->deviceIDPath);
    if (!deviceFile)
        throw std::runtime_error("Failed to open device ID file");
    std::string device_id;
    if (!std::getline(deviceFile, device_id))
        throw std::runtime_error("Failed to read device ID file");
    if (device_id.empty())
        throw std::runtime_error("Device ID is empty");

    


    return result;
}





#include <string>
#include <cstdint>

std::string encrypt(const std::string& input, const std::string& key) {
    if (key.empty()) return "";

    constexpr char hex[] = "0123456789ABCDEF";
    std::string output;
    output.reserve(input.size() * 2);

    for (size_t i = 0; i < input.size(); ++i) {
        uint8_t value = static_cast<uint8_t>(input[i])
                      ^ static_cast<uint8_t>(key[i % key.size()])
                      ^ static_cast<uint8_t>((i * 31 + 17) & 0xFF);

        output += hex[value >> 4];
        output += hex[value & 0x0F];
    }
    return output;
}

std::string decrypt(const std::string& input, const std::string& key) {
    if (key.empty() || input.size() % 2 != 0) return "";

    auto fromHex = [](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'F') return c - 'A' + 10;
        if (c >= 'a' && c <= 'f') return c - 'a' + 10;
        return -1;
    };

    std::string output;
    output.reserve(input.size() / 2);

    for (size_t i = 0; i < input.size(); i += 2) {
        int hi = fromHex(input[i]);
        int lo = fromHex(input[i + 1]);
        if (hi < 0 || lo < 0) return "";

        size_t pos = i / 2;
        uint8_t value = static_cast<uint8_t>((hi << 4) | lo);

        value ^= static_cast<uint8_t>(key[pos % key.size()])
               ^ static_cast<uint8_t>((pos * 31 + 17) & 0xFF);

        output += static_cast<char>(value);
    }
    return output;
}