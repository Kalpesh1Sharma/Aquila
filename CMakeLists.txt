cmake_minimum_required(VERSION 3.10)
project(QualcommStreamer VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

find_package(Threads REQUIRED)

add_executable(streamer_server 
    src/main.cpp 
    src/StreamingServer.cpp
)

target_link_libraries(streamer_server PRIVATE Threads::Threads)