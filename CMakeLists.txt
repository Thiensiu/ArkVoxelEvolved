cmake_minimum_required(VERSION 3.20)
cmake_policy(SET CMP0091 NEW)

set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "Embedded" CACHE STRING "" FORCE)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>" CACHE STRING "" FORCE)

project(ArkVoxelEvolved VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(USE_MSVC_RUNTIME_LIBRARY_DLL OFF CACHE BOOL "" FORCE)
set(SUPPORT_FILEFORMAT_BMP ON CACHE BOOL "" FORCE)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib/CMakeLists.txt")
    add_subdirectory("${CMAKE_CURRENT_SOURCE_DIR}/third_party/raylib" "${CMAKE_CURRENT_BINARY_DIR}/raylib-build" EXCLUDE_FROM_ALL)
else()
    include(FetchContent)
    set(FETCHCONTENT_UPDATES_DISCONNECTED ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 5.5
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(ArkVoxelEvolved ${PROJECT_SOURCES})

target_include_directories(ArkVoxelEvolved PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(ArkVoxelEvolved PRIVATE raylib)

if(WIN32)
    target_link_libraries(ArkVoxelEvolved PRIVATE winmm gdi32 opengl32)
    if(MSVC)
        target_compile_options(ArkVoxelEvolved PRIVATE
            /W3 /utf-8 /MP
            $<$<CONFIG:Release>:/O2 /fp:fast>
        )
        target_compile_definitions(ArkVoxelEvolved PRIVATE _CRT_SECURE_NO_WARNINGS NOMINMAX)
        set_target_properties(ArkVoxelEvolved PROPERTIES
            WIN32_EXECUTABLE $<NOT:$<CONFIG:Debug>>
        )
        target_link_options(ArkVoxelEvolved PRIVATE
            $<$<AND:$<CXX_COMPILER_ID:MSVC>,$<NOT:$<CONFIG:Debug>>>:/ENTRY:mainCRTStartup>
        )
    elseif(MINGW)
        target_compile_options(ArkVoxelEvolved PRIVATE -Wall -Wextra -O3 -ffast-math)
        target_link_options(ArkVoxelEvolved PRIVATE -static -static-libgcc -static-libstdc++)
        if(NOT CMAKE_BUILD_TYPE STREQUAL "Debug")
            target_link_options(ArkVoxelEvolved PRIVATE -mwindows)
        endif()
    endif()
endif()

set_target_properties(ArkVoxelEvolved PROPERTIES
    MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>"
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${CMAKE_CURRENT_BINARY_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${CMAKE_CURRENT_BINARY_DIR}"
)
