# RakNet library build configuration
add_library(RakNet STATIC
    BitStream_NoTemplate.cpp
    BitStream.cpp
    CheckSum.cpp
    GetTime.cpp
    RakSleep.cpp
    RakNetworkFactory.cpp
    RakPeer.cpp
    RakClient.cpp
    NetworkTypes.cpp
    Rand.cpp
    ReliabilityLayer.cpp
    InternalPacketPool.cpp
    network_vars.cpp
    SimpleMutex.cpp
    SocketLayer.cpp
    StringCompressor.cpp
    StringTable.cpp
    DataBlockEncryptor.cpp
    DS_HuffmanEncodingTree.cpp
    SHA1.cpp
    RPCMap.cpp
    RakServer.cpp
)

# Add include directories
target_include_directories(RakNet PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/SAMP
)

# Platform-specific definitions and flags
if(UNIX AND NOT APPLE)
    target_compile_definitions(RakNet PRIVATE -DLINUX)
endif()

# Fix warnings
target_compile_options(RakNet PRIVATE 
    -Wno-deprecated-register 
    -Wno-deprecated-declarations 
    -Wno-write-strings
    -Wno-unsequenced
)

target_compile_definitions(RakNet PRIVATE RAKSAMP_CLIENT)

# Link required libraries
target_link_libraries(RakNet PUBLIC
    Threads::Threads
)