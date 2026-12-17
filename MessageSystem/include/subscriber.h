#pragma once

#include <string_view>
#include <functional>

#include "identifiers.h"
#include "message.h"

namespace arte::messageSys {

class MessageCore;

class Subscriber {
public:
    using Callback = std::function<void(const Message&)>;

    ~Subscriber();

    bool recv(Message& msg);
    void recvAsync(Callback onMessage);

    Subscriber(const Subscriber&) = delete;
    Subscriber& operator=(const Subscriber&) = delete;

private:
    friend class MessageSystem;

    Subscriber(std::string_view topic, MessageCore& msgCore);

    struct Impl;
    Impl* m_impl;
};

} // namespace arte::messageSys