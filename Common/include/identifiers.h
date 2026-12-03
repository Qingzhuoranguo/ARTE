#pragma once

#include <string>
#include <cstdint>
#include <string_view>

namespace arte {
using ComponentName = std::string;
using TopicName = std::string;
 
class TopicID {
public:
    TopicID(const ComponentName& componentName,
            const TopicName& topicName)
        : m_componentName(componentName),
          m_topicName(topicName),
          m_id(generateTopicID(m_componentName + '\0' + m_topicName)) {}

    uint64_t value() const noexcept {
        return m_id;
    }

    operator uint64_t() const noexcept {
        return m_id;
    }

    const ComponentName& componentName() const noexcept {
        return m_componentName;
    }

    const TopicName& topicName() const noexcept {
        return m_topicName;
    }

private:
    ComponentName m_componentName;
    TopicName m_topicName;
    uint64_t m_id = 0;

    static uint64_t generateTopicID(std::string_view s) noexcept {
        uint64_t hash = 14695981039346656037ULL;

        for (unsigned char c : s) {
            hash ^= static_cast<uint64_t>(c);
            hash *= 1099511628211ULL;
        }

        return hash;
    }
};




} // end of namespace arte