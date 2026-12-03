#pragma once

#include <string>
#include <cstdint>
#include <string_view>

namespace arte {
using ComponentName = std::string;
using TopicName = std::string;

class TopicID {
public:    
    TopicID ( std::string_view str );
    ~TopicID();
    uint64_t value() const noexcept;
    operator uint64_t() const noexcept;

private:
    struct Impl;
    Impl *m_impl;
};




} // end of namespace arte