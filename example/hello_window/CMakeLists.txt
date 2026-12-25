# You would do this in your project
#cmake_minimum_required(VERSION 3.20)
#
#project(window LANGUAGES CXX)
#
#add_subdirectory(../../ PLumGFX_build)

add_executable(window
        window.cpp
)

target_link_libraries(window PRIVATE PLumGFX::PLumGFX)