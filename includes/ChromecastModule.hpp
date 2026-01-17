//
// Created by jusra on 29-12-2025.
//

#ifndef NEXUSCHROMECASTMODULE_CHROMECASTMODULE_HPP
#define NEXUSCHROMECASTMODULE_CHROMECASTMODULE_HPP

#include "Modules/IModule.hpp"

class ChromecastModule : public IModule {
public:
    std::string getName() const override;
    void initialize(EventBus& bus) override;
    void shutdown() override;
};


#endif //NEXUSCHROMECASTMODULE_CHROMECASTMODULE_HPP