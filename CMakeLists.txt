cmake_minimum_required(VERSION 3.14)
project(cleverfox VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# ZLib
file(GLOB ZLIB_SOURCES src/ZLib/*.c)
add_library(cleverfox_zlib STATIC ${ZLIB_SOURCES})
target_include_directories(cleverfox_zlib PUBLIC src/ZLib)

# SmartFox
add_library(cleverfox STATIC
    src/Util/ByteArray.cpp
    src/Entities/Data/SFSDataWrapper.cpp
    src/Entities/Data/SFSObject.cpp
    src/Entities/Data/SFSArray.cpp
    src/Protocol/Serialization/DefaultObjectDumpFormatter.cpp
    src/Protocol/Serialization/DefaultSFSDataSerializer.cpp
    src/Core/PacketHeader.cpp
    src/Exceptions/SFSCodecError.cpp
    src/Exceptions/SFSError.cpp
)
target_include_directories(cleverfox PUBLIC src)
target_link_libraries(cleverfox PUBLIC cleverfox_zlib)
