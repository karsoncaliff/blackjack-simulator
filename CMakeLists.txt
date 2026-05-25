cmake_minimum_required(VERSION 4.2)
project(Blackjack)

set(CMAKE_CXX_STANDARD 20)

add_executable(Blackjack src/main.cpp)

target_compile_options(Blackjack PRIVATE -O3 -march=native)

target_include_directories(Blackjack PRIVATE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)