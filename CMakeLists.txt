cmake_minimum_required(VERSION 3.20)

project(PLumGFX LANGUAGES CXX)

set(PLUM_PLATFORM "DESKTOP" CACHE STRING "PLumGFX platform")
set_property(CACHE PLUM_PLATFORM PROPERTY STRINGS DESKTOP PLUM_OS)

add_library(PLumGFX STATIC
        src/core/application.cpp
        src/core/window.cpp
        src/core/time.cpp
        src/platform/window_factory.cpp
        src/input/input.cpp
)

target_compile_features(PLumGFX PUBLIC cxx_std_20)

target_include_directories(PLumGFX PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# GLM
add_subdirectory(external/glm)
target_link_libraries(PLumGFX PUBLIC glm::glm)

if(PLUM_PLATFORM STREQUAL "DESKTOP")
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

    add_subdirectory(external/glfw)

    target_sources(PLumGFX PRIVATE
            src/platform/GLFW/window_glfw.cpp
            src/platform/GLFW/glfw_events.cpp
            src/platform/GLFW/glfw_key_mapping.cpp
    )
    target_compile_definitions(PLumGFX PRIVATE PLUM_PLATFORM_DESKTOP)
    target_link_libraries(PLumGFX PRIVATE glfw)
elseif(PLUM_PLATFORM STREQUAL "PLUM_OS")
    target_compile_definitions(PLumGFX PRIVATE PLUM_PLATFORM_PLUM_OS)
else()
    message(FATAL_ERROR "Unsupported PLumGFX platform: ${PLUM_PLATFORM}")
endif()

if(WIN32)
    target_sources(PLumGFX PRIVATE
            src/platform/time/windows_timer.cpp
    )
elseif(UNIX AND NOT APPLE)
    target_sources(PLumGFX PRIVATE
            src/platform/time/linux_timer.cpp
    )
else()
    message(FATAL_ERROR "Unsupported platform")
endif()

add_library(PLumGFX::PLumGFX ALIAS PLumGFX)


# Examples
add_subdirectory(example/hello_window)