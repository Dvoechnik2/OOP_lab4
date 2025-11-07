cmake_minimum_required(VERSION 3.14)
project(lab4 VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20) # C++20 для concepts
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(lab4
        main.cpp
)

include(FetchContent)
FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.15.0
)

FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(tests
        tests/tests.cpp
)

target_link_libraries(tests GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(tests)