cmake_minimum_required(VERSION 3.20)

project(PLumGFX LANGUAGES CXX)

set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

add_subdirectory(external/glfw)

add_library(PLumGFX STATIC
        src/core/window.cpp
        src/platform/window_factory.cpp
)

set(PLUM_PLATFORM "DESKTOP" CACHE STRING "PLumGFX platform")

if(PLUM_PLATFORM STREQUAL "DESKTOP")
    target_sources(PLumGFX PRIVATE
            src/platform/glfw/window_glfw.cpp
    )
    target_compile_definitions(PLumGFX PRIVATE PLUM_PLATFORM_DESKTOP)

elseif(PLUM_PLATFORM STREQUAL "PLUM_OS")
endif()

target_link_libraries(PLumGFX PRIVATE glfw)

target_compile_features(PLumGFX PUBLIC cxx_std_20)

target_include_directories(PLumGFX PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_library(PLumGFX::PLumGFX ALIAS PLumGFX)