cmake_minimum_required(VERSION 3.21)
project(hotline_pabianitze C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

find_package(SDL3 REQUIRED CONFIG)

add_executable(hotline-pabianitze WIN32
    src/main.c
    src/game.c
    src/render.c
    src/loaders.c
    src/save.c
    src/platform.c
    src/thirdparty/stb_vorbis.c
)
# third-party code is kept as-is; don't drown the build in its warnings
if(NOT MSVC)
    set_source_files_properties(src/thirdparty/stb_vorbis.c PROPERTIES COMPILE_OPTIONS "-w")
endif()
target_link_libraries(hotline-pabianitze PRIVATE SDL3::SDL3 $<$<NOT:$<PLATFORM_ID:Windows>>:m>)

if(MSVC)
    target_compile_options(hotline-pabianitze PRIVATE /W3)
else()
    target_compile_options(hotline-pabianitze PRIVATE -Wall -Wextra -Wno-unused-parameter)
endif()

if(WIN32)
    # Ship SDL3.dll next to the executable; static libgcc for MinGW gcc
    # (zig links its runtime statically anyway).
    add_custom_command(TARGET hotline-pabianitze POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
                $<TARGET_RUNTIME_DLLS:hotline-pabianitze> $<TARGET_FILE_DIR:hotline-pabianitze>
        COMMAND_EXPAND_LISTS)
    if(CMAKE_C_COMPILER_ID STREQUAL "GNU")
        target_link_options(hotline-pabianitze PRIVATE -static-libgcc)
    endif()
    # GUI program (no console window); zig cc ignores the -mwindows CMake adds
    target_link_options(hotline-pabianitze PRIVATE -Wl,--subsystem,windows)
endif()
