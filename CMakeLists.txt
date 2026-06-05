cmake_minimum_required(VERSION 3.10)

project(PasswordManager)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(password_manager
    src/main.cpp
    src/EntryActions.cpp
    src/FileStorage.cpp
    src/PasswordGenerator.cpp
    src/MasterPassword.cpp
)

target_include_directories(password_manager PRIVATE src)

enable_testing()

add_executable(password_manager_tests
    tests/tests.cpp
    src/EntryActions.cpp
    src/FileStorage.cpp
    src/PasswordGenerator.cpp
)

target_include_directories(password_manager_tests PRIVATE src tests)

add_test(NAME PasswordManagerTests COMMAND password_manager_tests)