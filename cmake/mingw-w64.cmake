# Cross-compile for 64-bit Windows.
#
#   cmake -S . -B build-win -DCMAKE_TOOLCHAIN_FILE=cmake/mingw-w64.cmake \
#         -DSDL3_DIR=<SDL3-devel-mingw>/x86_64-w64-mingw32/lib/cmake/SDL3
#
# Uses x86_64-w64-mingw32-gcc when installed, otherwise `zig cc`, which
# ships its own MinGW-w64 headers and libraries.
set(CMAKE_SYSTEM_NAME Windows)
set(CMAKE_SYSTEM_PROCESSOR x86_64)

find_program(MINGW_GCC x86_64-w64-mingw32-gcc)
if(MINGW_GCC)
    set(CMAKE_C_COMPILER ${MINGW_GCC})
    set(CMAKE_RC_COMPILER x86_64-w64-mingw32-windres)
else()
    set(_zig ${CMAKE_CURRENT_LIST_DIR}/zig)
    set(CMAKE_C_COMPILER ${_zig}/x86_64-w64-mingw32-cc)
    set(CMAKE_AR ${_zig}/x86_64-w64-mingw32-ar CACHE FILEPATH "" FORCE)
    set(CMAKE_RANLIB ${_zig}/x86_64-w64-mingw32-ranlib CACHE FILEPATH "" FORCE)
endif()

# Look for libraries (SDL3) only in the target environment / given paths.
set(CMAKE_FIND_ROOT_PATH_MODE_PROGRAM NEVER)
set(CMAKE_FIND_ROOT_PATH_MODE_LIBRARY ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_INCLUDE ONLY)
set(CMAKE_FIND_ROOT_PATH_MODE_PACKAGE BOTH)
