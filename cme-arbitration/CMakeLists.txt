cmake_minimum_required(VERSION 3.16)
project(cme_arbitration CXX)

# C++20 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_BUILD_TYPE Release)

find_package(PkgConfig REQUIRED)
pkg_check_modules(LIBPCAP REQUIRED libpcap)

include_directories(${LIBPCAP_INCLUDE_DIRS} include)

# Linker flags for libpcap
add_library(cme_core
    src/Packet.cpp
    src/MetamakoTrailer.cpp
    src/PcapReader.cpp
    src/Arbiter.cpp
    src/Stats.cpp
)

# Core library
target_include_directories(cme_core PUBLIC include)
target_link_libraries(cme_core ${LIBPCAP_LIBRARIES})

# Main executable
add_executable(cme-arbitration src/main.cpp)
target_link_libraries(cme-arbitration cme_core)

enable_testing()
add_subdirectory(tests)