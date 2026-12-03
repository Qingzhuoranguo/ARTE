#pragma once

#include <string>
#include <vector>

#include "identifiers.h"
#include "message.h"

namespace arte::messageSys{

class Publisher {
public:
    TopicID publish (const TopicName& topic );
    
    bool send ( const Message& msg );
    bool sendSync ( const Message& msg );

    std::vector<ComponentName> getSubscribers() const;

private:
    Publisher();
    friend class MessageSystem;

    Publisher(const Publisher&) = delete;
    Publisher& operator=(const Publisher&) = delete;
    
    struct Impl;
    Impl *m_impl;
};





} //end of namespace arte::messageSys