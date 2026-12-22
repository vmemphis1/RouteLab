cmake_minimum_required(VERSION 3.20)
project(RouteLab LANGUAGES CXX)

set(CMAKE_CXX_EXTENSIONS OFF)

function(routelab_warnings target)
    if(MSVC)
        target_compile_options(${target} PRIVATE /W4 /permissive-)
    elseif(CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
        target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic -Wconversion -Wshadow)
    endif()
endfunction()

add_library(routelab STATIC src/grid.cpp)
target_include_directories(routelab PUBLIC include)
target_compile_features(routelab PUBLIC cxx_std_20)
routelab_warnings(routelab)

add_library(routelab_terminal STATIC src/terminal_renderer.cpp)
target_link_libraries(routelab_terminal PUBLIC routelab)
routelab_warnings(routelab_terminal)

add_executable(routelab_demo examples/demo.cpp)
target_link_libraries(routelab_demo PRIVATE routelab_terminal)
routelab_warnings(routelab_demo)

include(CTest)
if(BUILD_TESTING)
    add_executable(grid_tests tests/grid_tests.cpp)
    target_link_libraries(grid_tests PRIVATE routelab)
    routelab_warnings(grid_tests)
    add_test(NAME grid COMMAND grid_tests)

    add_executable(renderer_tests tests/renderer_tests.cpp)
    target_link_libraries(renderer_tests PRIVATE routelab_terminal)
    routelab_warnings(renderer_tests)
    add_test(NAME terminal_renderer COMMAND renderer_tests)
endif()
