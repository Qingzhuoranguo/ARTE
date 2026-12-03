#include "publisher.h"
#include "identifiers.h"

#include <memory>

namespace arte::messageSys {

struct Publisher::Impl {
    bool isPublished = false;
    std::unique_ptr<TopicID> topicID;
};

Publisher::Publisher() : m_impl(new Impl) {}


TopicID Publisher::publish(const TopicName& topic) {
    

    m_impl->topicID = std::make_unique<TopicID>( topic );
    m_impl->isPublished = true;
    return *(m_impl->topicID); // Return the TopicID of the published topic
}










} // end of namespace arte::messageSys