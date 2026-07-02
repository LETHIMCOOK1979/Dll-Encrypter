cmake_minimum_required(VERSION 3.14)
project(DllEncrypter VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Library target (the testable core logic)
add_library(xor_encrypt_lib
    src/xor_encrypt.cpp
)
target_include_directories(xor_encrypt_lib PUBLIC include)

# Main executable
add_executable(dll_encrypter src/main.cpp)
target_link_libraries(dll_encrypter PRIVATE xor_encrypt_lib)

# Testing
option(BUILD_TESTS "Build unit tests" ON)

if(BUILD_TESTS)
    enable_testing()
    include(FetchContent)

    FetchContent_Declare(
        googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.14.0
    )
    # Prevent overriding parent project's compiler/linker settings on Windows
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    FetchContent_MakeAvailable(googletest)

    add_executable(xor_encrypt_test
        tests/xor_encrypt_test.cpp
    )
    target_link_libraries(xor_encrypt_test PRIVATE xor_encrypt_lib GTest::gtest_main)

    include(GoogleTest)
    gtest_discover_tests(xor_encrypt_test)
endif()
