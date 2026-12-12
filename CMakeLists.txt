cmake_minimum_required(VERSION 3.22)
project(CampusLoop VERSION 1.0.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release)
endif()
if(MSVC)
    set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
endif()

option(CAMPUSLOOP_TESTS "Build the unit tests" ON)

include(cmake/Dependencies.cmake)

# Everything except main() lives in a library so the app and the tests share it.
file(GLOB_RECURSE CAMPUSLOOP_SOURCES CONFIGURE_DEPENDS src/*.cpp)
list(FILTER CAMPUSLOOP_SOURCES EXCLUDE REGEX "src/app/main\\.cpp$")
add_library(campusloop_core STATIC ${CAMPUSLOOP_SOURCES})
target_include_directories(campusloop_core PUBLIC src)
target_link_libraries(campusloop_core PUBLIC raylib sodium)
target_compile_definitions(campusloop_core PUBLIC CAMPUSLOOP_VERSION="${PROJECT_VERSION}")
if(MSVC)
    target_compile_options(campusloop_core PUBLIC /W3 /utf-8 /permissive-)
else()
    target_compile_options(campusloop_core PUBLIC -Wall)
endif()
if(WIN32)
    target_link_libraries(campusloop_core PUBLIC ws2_32 comdlg32 shell32 windowscodecs ole32 uuid)
endif()

add_executable(CampusLoop src/app/main.cpp)
target_link_libraries(CampusLoop PRIVATE campusloop_core)

if(WIN32)
    target_sources(CampusLoop PRIVATE CampusLoop.rc)
    # A normal desktop app: no console window behind it.
    set_target_properties(CampusLoop PROPERTIES WIN32_EXECUTABLE $<CONFIG:Release>)
    if(MSVC)
        target_link_options(CampusLoop PRIVATE $<$<CONFIG:Release>:/ENTRY:mainCRTStartup>)
        set_property(DIRECTORY PROPERTY VS_STARTUP_PROJECT CampusLoop)
        set_property(TARGET CampusLoop PROPERTY VS_DEBUGGER_WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}")
    elseif(MINGW)
        target_link_options(CampusLoop PRIVATE -static)
    endif()
endif()

if(EMSCRIPTEN)
    target_compile_options(campusloop_core PUBLIC -fexceptions)
    target_link_options(CampusLoop PRIVATE
        -fexceptions
        -sUSE_GLFW=3
        -sALLOW_MEMORY_GROWTH=1
        -sINITIAL_MEMORY=134217728
        -sSTACK_SIZE=1048576
        -sFORCE_FILESYSTEM=1
        -sEXPORTED_RUNTIME_METHODS=FS,IDBFS,HEAPF32,HEAPU8
        -lidbfs.js
        "SHELL:--preload-file ${CMAKE_SOURCE_DIR}/resources@/resources"
        "SHELL:--shell-file ${CMAKE_SOURCE_DIR}/web/shell.html")
    set_target_properties(CampusLoop PROPERTIES
        SUFFIX ".html"
        OUTPUT_NAME "index"
        RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/site"
        LINK_DEPENDS "${CMAKE_SOURCE_DIR}/web/shell.html")
    add_custom_command(TARGET CampusLoop POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy
            "${CMAKE_SOURCE_DIR}/web/icon.png"
            "${CMAKE_SOURCE_DIR}/resources/fonts/Inter-Medium.ttf"
            "${CMAKE_SOURCE_DIR}/resources/fonts/Inter-SemiBold.ttf"
            "$<TARGET_FILE_DIR:CampusLoop>")
else()
    # The app looks for resources/ next to the executable.
    add_custom_command(TARGET CampusLoop POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
            "${CMAKE_SOURCE_DIR}/resources" "$<TARGET_FILE_DIR:CampusLoop>/resources")
    if(CAMPUSLOOP_TESTS)
        enable_testing()
        add_subdirectory(tests)
    endif()
    install(TARGETS CampusLoop RUNTIME DESTINATION .)
    install(DIRECTORY resources DESTINATION .)
    install(FILES LICENSE CREDITS.md DESTINATION .)
endif()
