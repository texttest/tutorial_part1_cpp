# miniz, a zip library: CMake downloads it the first time you configure the build
include(FetchContent)
FetchContent_Declare(miniz
    URL https://github.com/richgel999/miniz/releases/download/3.1.2/miniz-3.1.2.zip
    URL_HASH SHA256=f0446d863f9c19926ad9483c523fdc42e42b8d4a6a431d27e09d49c79a140d9a
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(miniz)
add_library(miniz STATIC ${miniz_SOURCE_DIR}/miniz.c ${miniz_SOURCE_DIR}/miniz.h)
target_include_directories(miniz SYSTEM PUBLIC ${miniz_SOURCE_DIR})
# It's someone else's code, so don't show its warnings
set_property(TARGET miniz PROPERTY COMPILE_OPTIONS "")

add_executable(log_dump src/log_dump.cpp)
target_link_libraries(log_dump PRIVATE miniz)

# Prints what's in the archive that log_dump makes, for the tests
add_executable(read_dump test/read_dump.cpp)
target_link_libraries(read_dump PRIVATE miniz)

add_texttest(log_dump ld)
