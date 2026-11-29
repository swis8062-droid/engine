cmake_minimum_required(VERSION 3.22.1)
project(dce LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(dce SHARED
    main.cpp
    core/log.cpp
    core/math.cpp
    scene/world.cpp
    render/renderer.cpp
)

target_include_directories(dce PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_options(dce PRIVATE -Wall -Wextra -Wpedantic)

find_library(android-lib android)
find_library(log-lib log)
find_library(egl-lib EGL)
find_library(gles-lib GLESv3)

target_link_libraries(dce PRIVATE ${android-lib} ${log-lib} ${egl-lib} ${gles-lib})
