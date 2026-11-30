cmake_minimum_required(VERSION 3.22.1)
project(dce LANGUAGES C CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(NATIVE_APP_GLUE ${ANDROID_NDK}/sources/android/native_app_glue/android_native_app_glue.c)
add_library(dce SHARED
 main.cpp ${NATIVE_APP_GLUE}
 core/log.cpp core/math.cpp ai/agent.cpp ai/behavior_tree.cpp ai/controller.cpp
 scene/world.cpp scene/ecs.cpp scene/nav_grid.cpp
 render/renderer.cpp render/editor_ui.cpp render/shader.cpp
)
target_include_directories(dce PRIVATE ${CMAKE_CURRENT_SOURCE_DIR} ${ANDROID_NDK}/sources/android/native_app_glue)
target_compile_options(dce PRIVATE -Wall -Wextra -Wpedantic)
find_library(android-lib android)
find_library(log-lib log)
find_library(egl-lib EGL)
find_library(gles-lib GLESv3)
target_link_libraries(dce PRIVATE ${android-lib} ${log-lib} ${egl-lib} ${gles-lib})
