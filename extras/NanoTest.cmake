# Copyright 2025 Łukasz Kozłowski

# Licensed under the Apache License, Version 2.0 (the "License");
# you may not use this file except in compliance with the License.
# You may obtain a copy of the License at

#     http://www.apache.org/licenses/LICENSE-2.0

# Unless required by applicable law or agreed to in writing, software
# distributed under the License is distributed on an "AS IS" BASIS,
# WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
# See the License for the specific language governing permissions and
# limitations under the License.

function(nanotest_discover_tests)
    cmake_parse_arguments(PARSE_ARGV 0 argument "" "TEST_EXECUTABLE" "")
    execute_process(COMMAND ${argument_TEST_EXECUTABLE} --list-tests
                    OUTPUT_VARIABLE list_tests_output
                    RESULT_VARIABLE list_tests_result)
    if(NOT ${list_tests_result} EQUAL 0)
        message(FATAL_ERROR
                "Failed to list test names from executable ${argument_TEST_EXECUTABLE}:\n"
                "  Output: ${list_tests_output}\n"
                "  Result: ${list_tests_result}")
    endif()
    string(STRIP ${list_tests_output} list_tests_output)
    string(REPLACE "\n" ";" test_names ${list_tests_output})
    foreach(test_name IN LISTS test_names)
        message(STATUS "Adding test: ${test_name}")
        add_test(NAME ${test_name}
                 COMMAND ${argument_TEST_EXECUTABLE} --run-test ${test_name})
    endforeach()
endfunction()