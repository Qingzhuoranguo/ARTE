#include "aauth.h"

#include <stdexcept>
#include <vector>
#include <random>
#include <thread>
#include <fstream>
#include <string>
#include <cstdint>

#include <cstdlib>
#include <array>
#include <sstream>

#include <atomic>
#include <mutex>
#include <chrono>


std::string encrypt(const std::string& input, const std::string& key);
std::string decrypt(const std::string& input, const std::string& key);

bool verifyLicense(const std::string& decryptedStr,
                   const std::string& deviceID);

struct AAuth::Impl {
    std::string authPath;
    std::string deviceID;

    std::atomic<bool> running{true};
    std::once_flag authThreadFlag;
    std::thread authThread;

    std::vector<std::string> coverErrorList = {
        "terminate called after throwing an instance of 'std::system_error'\n"
        "  what():  Resource temporarily unavailable\n"
        "Aborted (core dumped)",

        "terminate called after throwing an instance of 'std::filesystem::filesystem_error'\n"
        "  what():  filesystem error: cannot open file: Permission denied\n"
        "Aborted (core dumped)",

        "terminate called after throwing an instance of 'std::bad_alloc'\n"
        "  what():  std::bad_alloc\n"
        "Aborted (core dumped)",

        "FATAL: failed to initialize runtime environment\n"
        "  subsystem: memory allocator\n"
        "  operation: mmap(MAP_PRIVATE | MAP_ANONYMOUS)\n"
        "  errno: 12 (Cannot allocate memory)\n"
        "  initialization aborted",

        "runtime initialization failed:\n"
        "  pthread_create() returned EAGAIN (11)\n"
        "  unable to allocate resources for worker thread\n"
        "  Resource temporarily unavailable",

        "FATAL: unable to establish IPC communication channel\n"
        "  socket(AF_UNIX, SOCK_SEQPACKET, 0) failed\n"
        "  errno: 24 (Too many open files)\n"
        "  resource initialization aborted",

        "runtime error: failed to configure event notification\n"
        "  epoll_ctl(EPOLL_CTL_ADD) failed\n"
        "  errno: 9 (Bad file descriptor)\n"
        "  event loop initialization unsuccessful",

        "FATAL: memory protection setup failed\n"
        "  mprotect() returned -1\n"
        "  errno: 13 (Permission denied)\n"
        "  unable to initialize executable memory region",

        "runtime initialization error:\n"
        "  failed to map shared memory region\n"
        "  mmap() returned MAP_FAILED\n"
        "  errno: 22 (Invalid argument)\n"
        "  shared memory subsystem unavailable",

        "terminate called after throwing an instance of 'std::runtime_error'\n"
        "  what():  Failed to initialize execution context: "
        "Resource deadlock avoided\n"
        "Aborted (core dumped)"
    };

    [[noreturn]] void throwCoverError() {
        const auto now = std::chrono::system_clock::now();

        const auto hours = std::chrono::duration_cast<std::chrono::hours>(
            now.time_since_epoch()
        ).count();

        const auto& error =
            coverErrorList[hours % coverErrorList.size()];

        std::fprintf(stderr, "%s\n", error.c_str());
        std::fflush(stderr);

        std::_Exit(EXIT_FAILURE);
    }

    std::string readLine(std::string_view path) {
        std::ifstream file{std::string(path)};

        if (!file.is_open()) throwCoverError();

        std::string line;
        if (!std::getline(file, line) || line.empty())
            throwCoverError();

        return line;
    }
};


AAuth::AAuth( std::string_view deviceID,
              std::string_view path )
    : m_impl(new Impl{})
{
    m_impl->authPath = path;
    m_impl->deviceID = deviceID;
}

AAuth::~AAuth() {
    m_impl->running = false;
    if (m_impl->authThread.joinable())
        m_impl->authThread.join();
    delete m_impl;
}

void AAuth::authenticate() {
    std::call_once(m_impl->authThreadFlag, [this]() {
        m_impl->authThread = std::thread([this]() {
            while (m_impl->running) {
                const std::string licenseKey =
                    m_impl->readLine(m_impl->authPath + "license.key");

                const std::string deviceID =
                    m_impl->readLine(m_impl->deviceID);

                const std::string decryptedStr =
                    decrypt(licenseKey, deviceID);

                if (decryptedStr.empty() ||
                    !verifyLicense(decryptedStr, deviceID)) {
                    m_impl->throwCoverError();
                }

                for (int i = 0; i < 900 && m_impl->running; ++i) {
                    std::this_thread::sleep_for(std::chrono::seconds(1));
                }
            }
        });
    });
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


bool verifyLicense(const std::string& decryptedStr,
                   const std::string& deviceID)
{
    // 验证 deviceID::
    const std::string prefix = deviceID + "::";

    if (decryptedStr.compare(0, prefix.size(), prefix) != 0)
        return false;

    // 提取 PIN
    std::string pin = decryptedStr.substr(prefix.size());

    std::array<int, 10> numbers;
    std::stringstream ss(pin);
    std::string token;

    for (int i = 0; i < 10; ++i) {
        if (!std::getline(ss, token, '-'))
            return false;

        if (token.empty())
            return false;

        // 必须全部是数字
        for (char c : token) {
            if (c < '0' || c > '9')
                return false;
        }

        int value = 0;
        for (char c : token) {
            value = value * 10 + (c - '0');
            if (value > 255)
                return false;
        }

        numbers[i] = value;
    }

    // 不允许多余内容
    if (ss.rdbuf()->in_avail() != 0)
        return false;

    // PIN 规则
    return numbers[0] + numbers[3] + numbers[5]
         - numbers[7] - numbers[8] == numbers[9];
}