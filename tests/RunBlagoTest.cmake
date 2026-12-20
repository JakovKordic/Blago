execute_process(
    COMMAND "${BLAGO_EXECUTABLE}" "${TEST_SOURCE}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE actual_output
    ERROR_VARIABLE error_output
)

if(DEFINED EXPECTED_ERROR)
    if(result EQUAL 0)
        message(FATAL_ERROR
            "Expected runtime error, but execution succeeded."
        )
    endif()

    file(READ "${EXPECTED_FILE}" expected_error)

    string(STRIP "${expected_error}" expected_error)
    string(STRIP "${error_output}" actual_error)

    if(NOT actual_error MATCHES "${expected_error}")
        message(FATAL_ERROR
            "Unexpected runtime error.\nExpected:\n${expected_error}\nActual:\n${actual_error}"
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