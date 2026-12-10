cmake_minimum_required(VERSION 3.20)
project(redro_native_host C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(REDRO_DATA_DIR "${CMAKE_SOURCE_DIR}" CACHE PATH "Root directory containing the Redro desktop shell")

find_package(PkgConfig REQUIRED)
pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)
pkg_check_modules(WEBKITGTK REQUIRED IMPORTED_TARGET webkitgtk-6.0)

add_executable(redro-host
    src/main.c
    src/app_catalog.c
)
target_link_libraries(redro-host PRIVATE PkgConfig::GTK4 PkgConfig::WEBKITGTK)
target_compile_definitions(redro-host PRIVATE REDRO_DATA_DIR="${REDRO_DATA_DIR}")
target_compile_options(redro-host PRIVATE -Wall -Wextra -Wpedantic -Werror)
install(TARGETS redro-host RUNTIME DESTINATION bin)
