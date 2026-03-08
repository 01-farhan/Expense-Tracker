cmake_minimum_required(VERSION 3.16)

project(ExpenseTracker
    VERSION     1.0.0
    DESCRIPTION "Personal Expense Tracker – CLI application"
    LANGUAGES   CXX
)



set(CMAKE_CXX_STANDARD          17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS        OFF)



if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()



if(MSVC)
    add_compile_options(/W4 /WX)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wconversion -Wshadow)
endif()



set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)



include(FetchContent)

# nlohmann/json (header-only)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG        v3.11.3
    GIT_SHALLOW    TRUE
)


FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
    GIT_SHALLOW    TRUE
)


set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_MakeAvailable(nlohmann_json googletest)



add_library(expense_core STATIC
    src/expense.cpp
    src/expense_manager.cpp
    src/storage.cpp
    src/cli.cpp
)

target_include_directories(expense_core
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)

target_link_libraries(expense_core
    PUBLIC
        nlohmann_json::nlohmann_json
)


if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(expense_core PUBLIC stdc++fs)
elseif(CMAKE_CXX_COMPILER_ID STREQUAL "Clang" AND CMAKE_CXX_COMPILER_VERSION VERSION_LESS 9.0)
    target_link_libraries(expense_core PUBLIC c++fs)
endif()



add_executable(expense src/main.cpp)

target_link_libraries(expense
    PRIVATE
        expense_core
)



enable_testing()

add_executable(expense_tests
    tests/test_expense.cpp
    tests/test_manager.cpp
)

target_link_libraries(expense_tests
    PRIVATE
        expense_core
        GTest::gtest
        GTest::gtest_main
)

include(GoogleTest)
gtest_discover_tests(expense_tests)



install(TARGETS expense
    RUNTIME DESTINATION bin
)

install(DIRECTORY data/
    DESTINATION share/expense-tracker/data
)

# ── Optional Qt GUI ───────────────────────────────────────────────────────────
# The GUI subdirectory is included automatically when Qt6 is found.
# To disable: cmake -B build -DBUILD_GUI=OFF
option(BUILD_GUI "Build the Qt desktop GUI" ON)

if(BUILD_GUI)
    find_package(Qt6 QUIET COMPONENTS Core Gui Widgets Charts)
    if(Qt6_FOUND)
        message(STATUS "  Qt6 found – building desktop GUI")
        add_subdirectory(gui)
    else()
        message(STATUS "  Qt6 not found – skipping GUI (CLI still builds)")
        message(STATUS "  To build GUI: install Qt6 and set CMAKE_PREFIX_PATH")
    endif()
endif()



message(STATUS "----------------------------------------------------")
message(STATUS "  Project : ${PROJECT_NAME} v${PROJECT_VERSION}")
message(STATUS "  C++     : ${CMAKE_CXX_STANDARD}")
message(STATUS "  Build   : ${CMAKE_BUILD_TYPE}")
message(STATUS "  Output  : ${CMAKE_RUNTIME_OUTPUT_DIRECTORY}")
message(STATUS "----------------------------------------------------")
