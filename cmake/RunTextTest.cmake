# Runs one TextTest suite in the console: see add_texttest in TextTest.cmake.
#
# texttestc asks "Approve?" after each failed test. CTest would leave it waiting for an answer, so
# its standard input is the null device instead: that answers "continue". It exits with 1 if any
# test failed, and then so does this script.
if(CMAKE_HOST_WIN32)
    set(null_device NUL)
else()
    set(null_device /dev/null)
endif()

execute_process(COMMAND texttestc -d ${SUITE} -a ${APPLICATION} -con
                INPUT_FILE ${null_device}
                RESULT_VARIABLE result)
if(NOT result EQUAL 0)
    message(FATAL_ERROR "TextTest: some tests in ${SUITE} failed (${result})")
endif()
