//
// Created by jusra on 2-1-2026.
//

#ifndef NEXUSCHROMECASTMODULE_GOCHROMECAST_HPP
#define NEXUSCHROMECASTMODULE_GOCHROMECAST_HPP

#include <string>
#include "IChromecast.hpp"

class GoChromecast : public IChromecast {
public:
    void play(std::string ip, std::string mediaUrl) override;
    void stop(std::string ip) override;
};

#endif //NEXUSCHROMECASTMODULE_GOCHROMECAST_HPP