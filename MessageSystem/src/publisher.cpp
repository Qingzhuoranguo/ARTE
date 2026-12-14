#include "publisher.h"
#include "identifiers.h"

#include <memory>

namespace arte::messageSys {

struct Publisher::Impl {
    bool isPublished = false;
    std::unique_ptr<TopicID> topicID;
};

Publisher::Publisher(std::string_view topic, MessageCore& msgCore)
 : m_impl(new Impl) 
{

}










} // end of namespace arte::messageSys