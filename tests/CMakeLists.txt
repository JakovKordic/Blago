set(LITERAL_TESTS
    integer_literals
    float_literals
    boolean_literals
    character_literals
    string_literals
)

set(EXPRESSION_TESTS
    arithmetic_precedence
    unary_operators
    modulo_operator
    comparison_operators
    logical_operators
    string_concatenation
    mixed_numeric_types
    nested_expressions
    combined_expressions
    equality_operators
    numeric_edge_cases
    operator_precedence
    string_edge_cases
    expression_combinations
    mixed_numeric_types_error
    mixed_numeric_subtraction_error
    invalid_subtraction_types_error
    float_modulo_by_zero_error
    integer_multiplication_overflow_error
    float_multiplication_overflow_error
)

set(VARIABLE_TESTS
    declaration_with_initializer
    assignment_after_declaration
    uninitialized_variable_assignment
    uninitialized_variable_read
    multiple_reassignments
    variables_in_expressions
    outer_scope_access
    variable_shadowing
    scope_lifetime
    function_scope_variables
    bool_to_int_conversion
    bool_to_float_conversion
    bool_to_char_conversion
    char_to_int_conversion
    char_to_float_conversion
)

set(CONTROL_FLOW_TESTS
    if_basic
    if_else
    else_if_chain
    nested_if
    if_complex_conditions
    while_basic
    while_nested
    while_break_continue
    for_basic
    for_header_variants
    for_nested
    for_break_continue
    nested_break_continue
    control_flow_scopes
)

set(FUNCTION_TESTS
    function_basic_calls
    function_calls_in_expressions
    function_call_before_definition
    function_return_types
    function_parameter_types
    function_overloading
    recursion
    mutual_recursion
    function_scopes
    nested_function_calls
    return_in_nested_blocks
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

foreach(test_name IN LISTS EXPRESSION_TESTS)
    if(test_name MATCHES "_error$")
        set(expected_error_arg -DEXPECTED_ERROR=TRUE)
    else()
        set(expected_error_arg)
    endif()

    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            -DBLAGO_EXECUTABLE=$<TARGET_FILE:blago>
            -DTEST_SOURCE=${CMAKE_CURRENT_SOURCE_DIR}/language/expressions/${test_name}.blg
            -DEXPECTED_FILE=${CMAKE_CURRENT_SOURCE_DIR}/language/expressions/${test_name}.expected
            ${expected_error_arg}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/RunBlagoTest.cmake
    )
endforeach()

foreach(test_name IN LISTS VARIABLE_TESTS)
    if(test_name STREQUAL "uninitialized_variable_read")
        set(expected_error_arg -DEXPECTED_ERROR=TRUE)
    else()
        set(expected_error_arg)
    endif()

    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            -DBLAGO_EXECUTABLE=$<TARGET_FILE:blago>
            -DTEST_SOURCE=${CMAKE_CURRENT_SOURCE_DIR}/language/variables/${test_name}.blg
            -DEXPECTED_FILE=${CMAKE_CURRENT_SOURCE_DIR}/language/variables/${test_name}.expected
            ${expected_error_arg}
            -P ${CMAKE_CURRENT_SOURCE_DIR}/RunBlagoTest.cmake
    )
endforeach()

foreach(test_name IN LISTS CONTROL_FLOW_TESTS)
    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            -DBLAGO_EXECUTABLE=$<TARGET_FILE:blago>
            -DTEST_SOURCE=${CMAKE_CURRENT_SOURCE_DIR}/language/control_flow/${test_name}.blg
            -DEXPECTED_FILE=${CMAKE_CURRENT_SOURCE_DIR}/language/control_flow/${test_name}.expected
            -P ${CMAKE_CURRENT_SOURCE_DIR}/RunBlagoTest.cmake
    )
endforeach()

foreach(test_name IN LISTS FUNCTION_TESTS)
    add_test(
        NAME ${test_name}
        COMMAND ${CMAKE_COMMAND}
            -DBLAGO_EXECUTABLE=$<TARGET_FILE:blago>
            -DTEST_SOURCE=${CMAKE_CURRENT_SOURCE_DIR}/language/functions/${test_name}.blg
            -DEXPECTED_FILE=${CMAKE_CURRENT_SOURCE_DIR}/language/functions/${test_name}.expected
            -P ${CMAKE_CURRENT_SOURCE_DIR}/RunBlagoTest.cmake
    )
endforeach()

add_executable(type_system_tests
    unit/type_system_tests.cpp
    ${PROJECT_SOURCE_DIR}/src/types/TypeSystem.cpp
)

target_include_directories(type_system_tests PRIVATE ${PROJECT_SOURCE_DIR}/src)

set(TYPE_SYSTEM_TESTS
    value_types
    convert_value
    can_implicitly_convert
    arithmetic_result_type
)

foreach(test_name IN LISTS TYPE_SYSTEM_TESTS)
    add_test(
        NAME type_system_${test_name}
        COMMAND type_system_tests ${test_name}
    )
endforeach()
