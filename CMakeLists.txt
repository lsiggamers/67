cmake_minimum_required(VERSION 3.20)

project(AppLauncher LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    "cpp_files/*.cpp"
)

add_executable(AppLauncher ${SOURCES})

target_include_directories(AppLauncher PRIVATE
    h_files
    include
)

find_package(PkgConfig REQUIRED)
pkg_check_modules(RAYLIB REQUIRED IMPORTED_TARGET raylib)

target_link_libraries(AppLauncher PRIVATE
    PkgConfig::RAYLIB
)

file(COPY assets DESTINATION ${CMAKE_BINARY_DIR})
