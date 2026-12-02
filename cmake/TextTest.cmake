# add_texttest(<exercise> <application>)
#
# Adds a CTest test, named after the exercise folder, that runs the TextTest suite in
# <exercise folder>/test/texttest in the console, for the application <application> (the
# extension of its config file). Needs 'texttestc' on the PATH. Build first, then e.g.:
#
#   ctest --test-dir build -R hello_world --output-on-failure
#
# To view and approve differences, use the GUI instead: texttest -d test/texttest
function(add_texttest exercise application)
    add_test(NAME ${exercise}
             COMMAND ${CMAKE_COMMAND}
                     -DSUITE=${CMAKE_CURRENT_SOURCE_DIR}/test/texttest
                     -DAPPLICATION=${application}
                     -P ${PROJECT_SOURCE_DIR}/cmake/RunTextTest.cmake)
endfunction()
