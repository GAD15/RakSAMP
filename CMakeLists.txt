cmake_minimum_required(VERSION 3.10)
project(RakSAMP VERSION 0.8.6)

# Project options
option(BUILD_CLIENT "Build RakSAMP client" OFF)
option(BUILD_SERVER "Build RakSAMP server" OFF)

# Common build settings
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Fix common warnings
add_compile_options(-Wno-deprecated-declarations -Wno-write-strings)

# Define platform
if(UNIX AND NOT APPLE)
    add_definitions(-DLINUX)
endif()

# Case-sensitive filesystem handling
if(APPLE OR UNIX)
    add_definitions(-DCASE_SENSITIVE_FILESYSTEM)
endif()

# Required packages
find_package(Threads REQUIRED)

# RakNet subproject
add_subdirectory(raknet)

# Client component
if(BUILD_CLIENT)
    if(WIN32)
        add_executable(raksamp_client
            client/src/main.cpp
        )
    else()
        add_executable(raksamp_client
            client/src/minimal_main_unix.cpp
            client/src/netgame_unix.cpp
            client/src/xmlsets_unix.cpp
        )
    endif()

    target_include_directories(raksamp_client PRIVATE
        client/src
        raknet/include
        raknet/include/raknet
    )

    target_link_libraries(raksamp_client PRIVATE
        RakNet
        Threads::Threads
    )

    # Disable UI
    target_compile_definitions(raksamp_client PRIVATE
        CONSOLE_MODE
        NO_GUI
    )
endif()

# Server component 
if(BUILD_SERVER)
    add_executable(raksamp_server
        server/src/main.cpp
    )

    target_include_directories(raksamp_server PRIVATE
        server/src
        raknet/include
    )

    target_link_libraries(raksamp_server PRIVATE
        RakNet
        Threads::Threads
    )
endif()

# Installation
if(BUILD_CLIENT)
    install(TARGETS raksamp_client RUNTIME DESTINATION bin)
endif()
if(BUILD_SERVER)
    install(TARGETS raksamp_server RUNTIME DESTINATION bin)
endif()
