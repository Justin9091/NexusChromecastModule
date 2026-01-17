//
// Created by jusra on 2-1-2026.
//

#ifndef NEXUSCHROMECASTMODULE_ICHROMECAST_HPP
#define NEXUSCHROMECASTMODULE_ICHROMECAST_HPP

class IChromecast {
public:
    virtual ~IChromecast() = default;

    virtual void play(std::string ip, std::string mediaUrl) = 0;
    virtual void stop(std::string ip) = 0;
};

#endif //NEXUSCHROMECASTMODULE_ICHROMECAST_HPP