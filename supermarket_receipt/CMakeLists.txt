# The production code, as a library
set(supermarket_sources
    src/discount.h
    src/offer.h
    src/product.cpp src/product.h
    src/product_quantity.h
    src/product_unit.h
    src/receipt.cpp src/receipt.h
    src/receipt_item.h
    src/shopping_cart.cpp src/shopping_cart.h
    src/special_offer_type.h
    src/supermarket_catalog.h
    src/teller.cpp src/teller.h)

# Buggy variants of the code, for practising reading test results: see README.md.
# With '-DEXERCISE=3', the files in src/exercise3 are built instead of the ones of the same name in
# src, e.g. 'cmake ../build -DEXERCISE=3'. It stays set until you clear it: 'cmake ../build -DEXERCISE='
set(EXERCISE "" CACHE STRING "Supermarket Receipt: the number of the variant of the code to build, from src/exercise<N>. Empty for the normal code")
if(NOT EXERCISE STREQUAL "")
    set(exercise_dir ${CMAKE_CURRENT_SOURCE_DIR}/src/exercise${EXERCISE})
    if(NOT IS_DIRECTORY ${exercise_dir})
        message(FATAL_ERROR "No such exercise: there is no folder ${exercise_dir}")
    endif()
    file(GLOB replaced_files RELATIVE ${exercise_dir} ${exercise_dir}/*)
    foreach(file IN LISTS replaced_files)
        list(TRANSFORM supermarket_sources REPLACE "^src/${file}$" "src/exercise${EXERCISE}/${file}")
    endforeach()
    message(STATUS "Supermarket Receipt: building the variant in src/exercise${EXERCISE}")
endif()

add_library(supermarket STATIC ${supermarket_sources})
target_include_directories(supermarket PUBLIC src)

# The test rig that TextTest runs, with the other code it needs to test the production code
add_executable(supermarket_test_rig
    test/test_rig.cpp
    test/csv_file.cpp test/csv_file.h
    test/fake_catalog.cpp test/fake_catalog.h
    test/receipt_printer.cpp test/receipt_printer.h)
target_link_libraries(supermarket_test_rig PRIVATE supermarket)

add_texttest(supermarket_receipt sr)
