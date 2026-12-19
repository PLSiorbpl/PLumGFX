cmake_minimum_required(VERSION 3.20)

project(window LANGUAGES CXX)

add_subdirectory(../../ PLumGFX_build)

add_executable(window
        window.cpp
)

target_compile_definitions(PLumGFX PRIVATE
        PLUM_PLATFORM_DESKTOP
        #PLUM_PLATFORM_PLUM_OS
)

target_link_libraries(window PRIVATE PLumGFX)