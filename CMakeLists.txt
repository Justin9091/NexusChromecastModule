cmake_minimum_required(VERSION 3.20)

project(NexusChromecastModule VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# ---------------------------------------------
# NexusCore path
# ---------------------------------------------
set(DEFAULT_NEXUS_DIR "${CMAKE_CURRENT_SOURCE_DIR}/../NexusMainFrame/cmake-build-debug")
set(NEXUS_DIR "${DEFAULT_NEXUS_DIR}" CACHE PATH "Path to NexusCore build directory")

list(APPEND CMAKE_PREFIX_PATH "${NEXUS_DIR}/lib/cmake/NexusCore")

find_package(NexusCore REQUIRED)
message(STATUS "Using NexusCore from: ${NEXUS_DIR}")

# ---------------------------------------------
# Dependencies
# ---------------------------------------------
find_package(nlohmann_json QUIET)
if(NOT nlohmann_json_FOUND)
    include(FetchContent)
    FetchContent_Declare(
            nlohmann_json
            GIT_REPOSITORY https://github.com/nlohmann/json.git
            GIT_TAG v3.11.3
    )
    FetchContent_MakeAvailable(nlohmann_json)
endif()

# ---------------------------------------------
# Library
# ---------------------------------------------
add_library(NexusChromecastModule SHARED
        library.cpp
        src/ChromecastModule.cpp
        src/chromecast/GoChromecast.cpp
        includes/chromecast/IChromecast.hpp
        includes/chromecast/GoChromecast.hpp
)

# Include paths (BELANGRIJK)
target_include_directories(NexusChromecastModule
        PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/src
        ${CMAKE_CURRENT_SOURCE_DIR}/includes
        ${NEXUS_DIR}/../includes
)

# Link libraries
target_link_libraries(NexusChromecastModule
        PRIVATE
        Nexus::nexus_core
        nlohmann_json::nlohmann_json
        ws2_32
        winhttp
)

# DLL / build settings
set_target_properties(NexusChromecastModule PROPERTIES
        PREFIX ""
        UNITY_BUILD ON
        UNITY_BUILD_BATCH_SIZE 0
        CXX_VISIBILITY_PRESET hidden
        VISIBILITY_INLINES_HIDDEN ON
)

# ---------------------------------------------
# Post-build: copy module
# ---------------------------------------------
set(NEXUS_MODULES_DIR "${NEXUS_DIR}/modules")

add_custom_command(
        TARGET NexusChromecastModule POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E make_directory "${NEXUS_MODULES_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:NexusChromecastModule>
        "${NEXUS_MODULES_DIR}/"
        COMMENT "Copying module to Nexus modules directory (if changed)"
        VERBATIM
)

message(STATUS "Module will be copied to: ${NEXUS_MODULES_DIR}")
