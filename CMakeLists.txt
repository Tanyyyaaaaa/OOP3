cmake_minimum_required(VERSION 3.10)
project(FiguresProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Все исходные файлы
set(MAIN_SOURCES
    point.cpp
    figure.cpp
    triangle.cpp
    square.cpp
    octagon.cpp
    array.cpp
    main.cpp
)

set(TEST_SOURCES
    point.cpp
    figure.cpp
    triangle.cpp
    square.cpp
    octagon.cpp
    array.cpp
    figures_tests.cpp
)

# Основная программа
add_executable(figures_program ${MAIN_SOURCES})
target_compile_options(figures_program PRIVATE -Wall -Wextra)

# Тесты
find_package(GTest REQUIRED)
add_executable(figures_tests ${TEST_SOURCES})
target_link_libraries(figures_tests GTest::GTest GTest::Main)
target_compile_options(figures_tests PRIVATE -Wall -Wextra)

include(GoogleTest)
gtest_discover_tests(figures_tests)