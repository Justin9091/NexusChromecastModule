#include <iostream>

#include "includes/ChromecastModule.hpp"

extern "C" {
#ifdef _WIN32
    __declspec(dllexport)
#endif
    IModule* createModule() {
        return new ChromecastModule();
    }
}
