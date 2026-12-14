#pragma once

#include <string>

struct CommunicationEndpoint
{
    std::string name;
    std::string audioInDevice;
    std::string audioOutDevice;

    CommunicationEndpoint() = delete;
};
