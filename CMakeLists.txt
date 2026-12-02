cmake_minimum_required(VERSION 3.21)
# C as well as C++, for miniz, the zip library that Log Dump uses
project(TextTestTutorial LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Every program goes in build/bin in this folder, e.g. build/bin/hello_world, whichever build
# folder the IDE or the command line uses, and whatever the configuration (Debug, Release...).
# The TextTest config files run the programs from there.
set(TUTORIAL_BIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${TUTORIAL_BIN_DIR})
foreach(config IN ITEMS Debug Release RelWithDebInfo MinSizeRel)
    string(TOUPPER ${config} config)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_${config} ${TUTORIAL_BIN_DIR})
endforeach()

# Show compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra)
endif()

enable_testing()
include(cmake/TextTest.cmake)
add_subdirectory(hello_world)
add_subdirectory(credit_card_validator)
add_subdirectory(acme_startup)
add_subdirectory(minesweeper)
add_subdirectory(log_dump)
add_subdirectory(search_replace)
add_subdirectory(supermarket_receipt)
