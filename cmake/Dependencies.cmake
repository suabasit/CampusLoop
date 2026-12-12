include(FetchContent)
if(POLICY CMP0135)
    cmake_policy(SET CMP0135 NEW)
endif()

# raylib: window, input and drawing.
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(BUILD_GAMES OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
FetchContent_Declare(raylib
    URL https://github.com/raysan5/raylib/archive/refs/tags/6.2.tar.gz)
FetchContent_MakeAvailable(raylib)
# Off by default in raylib. Windows also has its own decoder for other formats.
target_compile_definitions(raylib PRIVATE SUPPORT_FILEFORMAT_JPG=1)

# libsodium: Argon2id password hashing and file encryption. Upstream ships
# autotools and Visual Studio projects only, so the portable C sources are
# compiled here. That gives the same code on Windows, Linux and WebAssembly.
FetchContent_Declare(libsodium
    URL https://github.com/jedisct1/libsodium/releases/download/1.0.22-RELEASE/libsodium-1.0.22.tar.gz
    URL_HASH SHA256=adbdd8f16149e81ac6078a03aca6fc03b592b89ef7b5ed83841c086191be3349
    SOURCE_SUBDIR do-not-configure)
FetchContent_MakeAvailable(libsodium)

set(SODIUM_ROOT "${libsodium_SOURCE_DIR}/src/libsodium")
set(SODIUM_GENERATED "${CMAKE_BINARY_DIR}/sodium-include")
file(COPY "${libsodium_SOURCE_DIR}/builds/msvc/version.h" "${SODIUM_ROOT}/include/sodium/export.h"
    DESTINATION "${SODIUM_GENERATED}/sodium")
file(GLOB_RECURSE SODIUM_SOURCES "${SODIUM_ROOT}/*.c")
add_library(sodium STATIC ${SODIUM_SOURCES})
target_include_directories(sodium SYSTEM
    PUBLIC "${SODIUM_ROOT}/include" "${SODIUM_GENERATED}"
    PRIVATE "${SODIUM_ROOT}/include/sodium" "${SODIUM_GENERATED}/sodium")
target_compile_definitions(sodium PUBLIC SODIUM_STATIC=1 PRIVATE CONFIGURED=1 NATIVE_LITTLE_ENDIAN=1)
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_compile_definitions(sodium PRIVATE _GNU_SOURCE HAVE_SYS_RANDOM_H HAVE_GETRANDOM HAVE_LINUX_COMPATIBLE_GETRANDOM)
endif()
if(WIN32)
    target_link_libraries(sodium PUBLIC advapi32)
endif()
if(MSVC)
    target_compile_options(sodium PRIVATE /w)
else()
    target_compile_options(sodium PRIVATE -w)
endif()

if(CAMPUSLOOP_TESTS AND NOT EMSCRIPTEN)
    FetchContent_Declare(doctest
        URL https://github.com/doctest/doctest/archive/refs/tags/v2.4.12.tar.gz
        SOURCE_SUBDIR do-not-configure)
    FetchContent_MakeAvailable(doctest)
endif()
