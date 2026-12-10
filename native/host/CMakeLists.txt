cmake_minimum_required(VERSION 3.20)
project(redro_native_host C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

get_filename_component(REDRO_REPOSITORY_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/../.." ABSOLUTE)
set(REDRO_DATA_DIR "${REDRO_REPOSITORY_ROOT}" CACHE PATH "Root directory containing the Redro source tree")
set(REDRO_SHELL_DIR "${REDRO_DATA_DIR}/desktop/prototype" CACHE PATH "Installed Redro desktop shell directory")

find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)

set(REDRO_BRIDGE_LIBRARY "${REDRO_DATA_DIR}/native/bridge-core/target/release/libredro_desktop_bridge_core.a")
if(NOT EXISTS "${REDRO_BRIDGE_LIBRARY}")
    message(FATAL_ERROR "Build native/bridge-core with cargo build --release before configuring the host")
endif()
pkg_check_modules(GTK4 REQUIRED IMPORTED_TARGET gtk4)
pkg_check_modules(WEBKITGTK REQUIRED IMPORTED_TARGET webkitgtk-6.0)
pkg_check_modules(JSON_GLIB REQUIRED IMPORTED_TARGET json-glib-1.0)

add_executable(redro-host
    src/main.c
    src/app_catalog.c
)
target_include_directories(redro-host PRIVATE "${REDRO_DATA_DIR}/native/bridge-core/include")
target_link_libraries(redro-host PRIVATE
    PkgConfig::GTK4
    PkgConfig::WEBKITGTK
    PkgConfig::JSON_GLIB
    "${REDRO_BRIDGE_LIBRARY}"
    Threads::Threads
    ${CMAKE_DL_LIBS}
    m
    rt
    util
)
target_compile_definitions(redro-host PRIVATE REDRO_SHELL_DIR="${REDRO_SHELL_DIR}")
target_compile_options(redro-host PRIVATE -Wall -Wextra -Wpedantic -Werror)
install(TARGETS redro-host RUNTIME DESTINATION bin)
install(FILES redro.desktop DESTINATION share/applications)
install(DIRECTORY "${REDRO_DATA_DIR}/desktop/prototype/" DESTINATION share/redro/desktop/prototype)
