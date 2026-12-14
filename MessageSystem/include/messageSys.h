#pragma once

#include <memory>
#include <string_view>

#include "publisher.h"
#include "subscriber.h"
// #include "request.h"
// #include "response.h"

namespace arte::messageSys {

class MessageSystem {
public:
    MessageSystem();
    ~MessageSystem();
    
    Publisher *publish ( std::string_view topic );
    // Subscriber *subscribe ( std::string_view topic );
    // Requester *request ( std::string_view topic );
    // Responder *respond ( std::string_view topic );
    
    MessageSystem(const MessageSystem&) = delete;
    MessageSystem& operator=(const MessageSystem&) = delete;
    
private:
    struct Impl;
    std::unique_ptr<Impl> m_impl;
};




} // end of namespace arte::messageSys
 
