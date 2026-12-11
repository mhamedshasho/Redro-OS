cmake_minimum_required(VERSION 3.20)
project(redro_native_host LANGUAGES C CXX)

include(CTest)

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
set_source_files_properties(src/app_catalog.c PROPERTIES LANGUAGE C)
target_link_libraries(redro-shell PRIVATE Qt6::Widgets PkgConfig::GIO)
target_compile_options(redro-shell PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-Wall;-Wextra;-Wpedantic;-Werror>
    $<$<COMPILE_LANGUAGE:C>:-Wall;-Wextra;-Wpedantic;-Werror>
)
install(TARGETS redro-shell RUNTIME DESTINATION bin)
install(FILES redro.desktop DESTINATION share/applications)
install(FILES redro-wallpapers.desktop DESTINATION share/applications)

if(BUILD_TESTING)
    add_executable(redro-app-catalog-tests
        tests/app_catalog_test.c
        src/app_catalog.c
    )
    target_link_libraries(redro-app-catalog-tests PRIVATE PkgConfig::GIO)
    target_include_directories(redro-app-catalog-tests PRIVATE src)
    target_compile_options(redro-app-catalog-tests PRIVATE
        -Wall -Wextra -Wpedantic -Werror
    )
    add_test(NAME app-catalog-validation COMMAND redro-app-catalog-tests)
endif()
