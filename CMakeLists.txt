cmake_minimum_required(VERSION 3.16)
project(vRPG VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find raylib
find_package(raylib 4.0 QUIET)
if (NOT raylib_FOUND)
    include(FetchContent)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.0
    )
    FetchContent_MakeAvailable(raylib)
endif()

# Collect all source files
file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(vRPG ${SOURCES})

target_include_directories(vRPG PRIVATE include)
target_link_libraries(vRPG PRIVATE raylib)

# Windows specific
if(WIN32)
    target_link_libraries(vRPG PRIVATE winmm)
    set_target_properties(vRPG PROPERTIES WIN32_EXECUTABLE FALSE)
endif()

# Copy executable to project root on build
add_custom_command(TARGET vRPG POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:vRPG> ${CMAKE_SOURCE_DIR}/vRPG$<TARGET_FILE_SUFFIX:vRPG>
)
