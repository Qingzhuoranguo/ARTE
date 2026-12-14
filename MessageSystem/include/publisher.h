#pragma once

#include <string_view>
#include <vector>

#include "identifiers.h"
#include "message.h"

namespace arte::messageSys{
class MessageCore;
class Publisher {
public:  
    bool send ( const Message& msg );
    bool sendSync ( const Message& msg );

    std::vector<ComponentName> getSubscribers() const;

private:
    Publisher(std::string_view topic, MessageCore& msgCore);
    friend class MessageSystem;

    Publisher(const Publisher&) = delete;
    Publisher& operator=(const Publisher&) = delete;
    
    struct Impl;
    Impl *m_impl;
};





} //end of namespace arte::messageSys