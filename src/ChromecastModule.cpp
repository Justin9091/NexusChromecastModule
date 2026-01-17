#include "../includes/ChromecastModule.hpp"
#include "Event/EventBus.hpp"
#include <iostream>

#include "chromecast/GoChromecast.hpp"
#include "chromecast/IChromecast.hpp"

std::string ChromecastModule::getName() const {
    return "ChromecastModule";
}

void ChromecastModule::initialize(EventBus &bus) {
    bus.subscribe("chromecast-play", [this](const Event &e) {
        std::string ip = "192.168.2.129";
        auto deviceName = std::any_cast<std::string>(e.data);
        getLogger().logInfo("Playing media on Chromecast device: " + deviceName);
        std::unique_ptr<IChromecast> chromecast = std::make_unique<GoChromecast>();
        chromecast->play(ip, deviceName);
    });
}

void ChromecastModule::shutdown() {
}
