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
    std::string authPath;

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
        throw std::runtime_error(
            coverErrorList[rd() % coverErrorList.size()]
        );
    }
};

AAuth& AAuth::instance( std::string_view path ) {
    static AAuth auth;
    return auth;
}

AAuth::AAuth()
    : m_impl(new Impl{})
{
}

AAuth::~AAuth() {
    delete m_impl;
}

int AAuth::authenticate() {
    static int result = 0;

    if (result != 0)
        return 0;

    return result;
}


// Encryption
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


// Decryption
std::string decrypt(const std::string& input, const std::string& key) {
    if (key.empty() || input.size() % 2 != 0)
        return "";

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

        if (hi < 0 || lo < 0)
            return "";

        size_t pos = i / 2;

        uint8_t value = static_cast<uint8_t>((hi << 4) | lo);

        value ^= static_cast<uint8_t>(key[pos % key.size()])
               ^ static_cast<uint8_t>((pos * 31 + 17) & 0xFF);

        output += static_cast<char>(value);
    }

    return output;
}