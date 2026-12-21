execute_process(
    COMMAND "${BLAGO_EXECUTABLE}" "${TEST_SOURCE}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE actual_output
    ERROR_VARIABLE error_output
)

if(DEFINED EXPECTED_ERROR)
    # BLAGO reports errors with exit code 1; anything else is a crash.
    if(NOT result EQUAL 1)
        message(FATAL_ERROR
            "Expected a reported error (exit code 1), got: ${result}\n${error_output}"
        )
    endif()

    # Everything shown in the terminal, including the error kind ("Runtime error: ").
    set(actual_terminal "${actual_output}${error_output}")
    file(READ "${EXPECTED_FILE}" expected_terminal)

    if(NOT actual_terminal STREQUAL expected_terminal)
        message(FATAL_ERROR
            "Error output mismatch.\nExpected:\n${expected_terminal}\nActual:\n${actual_terminal}"
        )
    endif()

    return()
endif()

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