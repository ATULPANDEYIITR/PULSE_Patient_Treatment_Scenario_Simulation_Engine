cmake_minimum_required(VERSION 3.20)

project(PULSE_Patient_Treatment_Scenario_Simulation_Engine VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pulse_core
    src/simulator.cpp
)
target_include_directories(pulse_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(pulse main.cpp)
target_link_libraries(pulse PRIVATE pulse_core)
target_compile_definitions(pulse PRIVATE PULSE_VERSION="${PROJECT_VERSION}")

if(MSVC)
    target_compile_options(pulse_core PRIVATE /W4 /permissive-)
    target_compile_options(pulse PRIVATE /W4 /permissive-)
else()
    target_compile_options(pulse_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(pulse PRIVATE -Wall -Wextra -Wpedantic)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(pulse_tests tests/test_simulator.cpp)
    target_link_libraries(pulse_tests PRIVATE pulse_core)
    if(MSVC)
        target_compile_options(pulse_tests PRIVATE /W4 /permissive-)
    else()
        target_compile_options(pulse_tests PRIVATE -Wall -Wextra -Wpedantic)
    endif()
    add_test(NAME pulse_unit_tests COMMAND pulse_tests)
    add_test(NAME pulse_cli_help COMMAND pulse --help)
    add_test(NAME pulse_cli_demo COMMAND pulse demo --iterations 1000 --seed 42)
    add_test(NAME pulse_cli_validate COMMAND pulse validate)
    add_test(NAME pulse_cli_rejects_zero_iterations COMMAND pulse demo --iterations 0)
    set_tests_properties(pulse_cli_rejects_zero_iterations PROPERTIES WILL_FAIL TRUE)
endif()

install(TARGETS pulse RUNTIME DESTINATION bin)
