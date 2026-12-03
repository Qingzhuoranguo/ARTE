#include "identifiers.h"

namespace arte {
static uint64_t generateTopicID(std::string_view s) noexcept {
    uint64_t hash = 14695981039346656037ULL;

    for (unsigned char c : s) {
        hash ^= static_cast<uint64_t>(c);
        hash *= 1099511628211ULL;
    }

    return hash;
}   

struct TopicID::Impl {
    uint64_t m_id;
};


TopicID::TopicID ( std::string_view str )
    : m_impl(new Impl) 
{
    m_impl->m_id = generateTopicID(str);
}

TopicID::~TopicID() {
    delete m_impl;
}

uint64_t TopicID::value() const noexcept {
    return m_impl->m_id;
}

TopicID::operator uint64_t() const noexcept {
    return m_impl->m_id;
}



} // end of namespace arte