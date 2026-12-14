#include <vector>


#include "messageSys.h"
#include "identifiers.h"
#include "msgCore.h"

namespace arte::messageSys {

struct MessageSystem::Impl {
    MessageCore msgCore;
    
    std::vector<std::unique_ptr<Publisher>> publishers;
    // std::vector<std::unique_ptr<Subscriber>> subscribers;
    // std::vector<std::unique_ptr<Requester>> requesters;
    // std::vector<std::unique_ptr<Responder>> responders;

    bool checkRegistry(std::string_view topic) {
        return true;
    }
};

MessageSystem::MessageSystem()
    : m_impl(std::make_unique<Impl>())
{
}

Publisher *MessageSystem::publish(std::string_view topic) {
    // check if topic is legal
    if (!m_impl->checkRegistry(topic)) {
        return nullptr;
    }

    // create publisher for the topic
    auto publisher = std::unique_ptr<Publisher>(
        new Publisher (topic, m_impl->msgCore)
    );
    m_impl->publishers.push_back(std::move(publisher));
    return m_impl->publishers.back().get();

}

// Subscriber *MessageSystem::subscribe(std::string_view topic) {

//     return nullptr;
// }

// Requester *MessageSystem::request(std::string_view topic) {

//     return nullptr;
// }

// Responder *MessageSystem::respond(std::string_view topic) {

//     return nullptr;
// }

MessageSystem::~MessageSystem(){
    
}
    
} // end of namespace arte::messageSys