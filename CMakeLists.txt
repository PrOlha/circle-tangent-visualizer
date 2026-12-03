cmake_minimum_required(VERSION 4.3)

set(CMAKE_TOOLCHAIN_FILE "C:/Users/HP/.vcpkg-clion/vcpkg/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
set(VCPKG_TARGET_TRIPLET "x64-mingw-dynamic" CACHE STRING "")

project(lab2)

set(CMAKE_CXX_STANDARD 20)

find_package(SFML 3 COMPONENTS Graphics Window System Audio Network REQUIRED)

add_executable(lab2 main.cpp)

target_link_libraries(lab2 PRIVATE SFML::Graphics SFML::Window SFML::System)