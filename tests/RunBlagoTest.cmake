execute_process(
    COMMAND "${BLAGO_EXECUTABLE}" "${TEST_SOURCE}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE actual_output
    ERROR_VARIABLE error_output
)

if(NOT result EQUAL 0)
    message(FATAL_ERROR
        "BLAGO execution failed:\n${error_output}"
    )
endif()

file(READ "${EXPECTED_FILE}" expected_output)

if(NOT actual_output STREQUAL expected_output)
    message(FATAL_ERROR
        "Output mismatch.\nExpected:\n${expected_output}\nActual:\n${actual_output}"
    )
endif()