cmake_minimum_required(VERSION 3.20)
project(redro_native_host LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(GIO REQUIRED IMPORTED_TARGET gio-2.0)
find_package(Qt6 REQUIRED COMPONENTS Widgets)
add_compile_definitions(QT_NO_KEYWORDS)

add_executable(redro-shell
    src/main.cpp
    src/app_catalog.c
)
add_executable(redro-widget
    src/widget.cpp
)
add_executable(redro-start
    src/start.cpp
    src/app_catalog.c
)
set_source_files_properties(src/app_catalog.c PROPERTIES LANGUAGE C)
target_link_libraries(redro-shell PRIVATE Qt6::Widgets PkgConfig::GIO)
target_link_libraries(redro-widget PRIVATE Qt6::Widgets)
target_link_libraries(redro-start PRIVATE Qt6::Widgets PkgConfig::GIO)
target_compile_options(redro-shell PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wpedantic;-Werror>
)
target_compile_options(redro-widget PRIVATE -Wall -Wextra -Wpedantic -Werror)
target_compile_options(redro-start PRIVATE -Wall -Wextra -Wpedantic -Werror)
install(TARGETS redro-shell RUNTIME DESTINATION bin)
install(TARGETS redro-widget RUNTIME DESTINATION bin)
install(TARGETS redro-start RUNTIME DESTINATION bin)
install(FILES redro.desktop redro-start.desktop DESTINATION share/applications)
