//
// Created by jusra on 2-1-2026.
//

#include "chromecast/GoChromecast.hpp"

#include <cstdlib>
#include <sstream>
#include <iostream>

namespace {
    // Pas dit pad aan als de executable elders staat
    constexpr const char* GO_CHROMECAST_BIN = "go-chromecast";
}

void GoChromecast::play(std::string ip, std::string mediaUrl) {
    std::stringstream cmd;
    cmd << GO_CHROMECAST_BIN
        << " -a " << ip
        << " load \"" << mediaUrl << "\"";

    std::cout << "[GoChromecast] Play: " << cmd.str() << std::endl;
    std::system(cmd.str().c_str());
}

void GoChromecast::stop(std::string ip) {
    std::stringstream cmd;
    cmd << GO_CHROMECAST_BIN
        << " -a " << ip
        << " stop";

    std::cout << "[GoChromecast] Stop: " << cmd.str() << std::endl;
    std::system(cmd.str().c_str());
}