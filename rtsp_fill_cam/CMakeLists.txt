#cmake file to run to compile the backend c rtsp stream
# fetches rtsp stream from ffmpeg and then puts pakcets into tism database



cmake_minimum_required(VERSION 3.22.1)
project(rtsp_c_backend
    VERSION 0.0.1
    LANGUAGES C        
)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(MAKE_C_FLAGS "-Wall -Wextra -Wpedantic")

# dependencies
#tism
#add_subdirectory("${CMAKE_SOURCE_DIR}/tism/tism-c/tism.h")

find_package(PkgConfig REQUIRED)

pkg_check_modules(FFMPEG REQUIRED IMPORTED_TARGET
    libavformat
)


add_library(tism STATIC
    tism.h
)

add_executable(c_backend src/backend_c_rtsp_stream.c)
target_link_libraries(
    PUBLIC PkgConfig::FFMPEG
    PUBLIC tism
)




