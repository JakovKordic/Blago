set(LITERAL_TESTS
    integer_literals
    float_literals
    boolean_literals
    character_literals
    string_literals
)

foreach(test_name IN LISTS LITERAL_TESTS)
    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            -DBLAGO_EXECUTABLE=$<TARGET_FILE:blago>
            -DTEST_SOURCE=${CMAKE_CURRENT_SOURCE_DIR}/language/literals/${test_name}.blg
            -DEXPECTED_FILE=${CMAKE_CURRENT_SOURCE_DIR}/language/literals/${test_name}.expected
            -P ${CMAKE_CURRENT_SOURCE_DIR}/RunBlagoTest.cmake
    )
endforeach()