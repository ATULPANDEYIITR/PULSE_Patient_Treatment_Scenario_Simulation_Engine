cmake_minimum_required(VERSION 3.20)

project(PULSE_Patient_Treatment_Scenario_Simulation_Engine VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(pulse_core
    src/simulator.cpp
)
add_library(PULSE::core ALIAS pulse_core)

target_include_directories(pulse_core PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)

add_executable(pulse main.cpp)
target_link_libraries(pulse PRIVATE PULSE::core)
target_compile_definitions(pulse PRIVATE PULSE_VERSION="${PROJECT_VERSION}")

if(MSVC)
    target_compile_options(pulse_core PRIVATE /W4 /WX /permissive-)
    target_compile_options(pulse PRIVATE /W4 /WX /permissive-)
else()
    target_compile_options(pulse_core PRIVATE -Wall -Wextra -Wpedantic -Werror)
    target_compile_options(pulse PRIVATE -Wall -Wextra -Wpedantic -Werror)
endif()

include(CTest)
if(BUILD_TESTING)
    add_executable(pulse_tests tests/test_simulator.cpp)
    target_link_libraries(pulse_tests PRIVATE PULSE::core)
    if(MSVC)
        target_compile_options(pulse_tests PRIVATE /W4 /WX /permissive-)
    else()
        target_compile_options(pulse_tests PRIVATE -Wall -Wextra -Wpedantic -Werror)
    endif()

    add_test(NAME pulse_unit_tests COMMAND pulse_tests)
    add_test(NAME pulse_cli_help COMMAND pulse --help)
    add_test(NAME pulse_cli_version COMMAND pulse --version)
    add_test(NAME pulse_cli_demo COMMAND pulse demo --iterations 1000 --seed 42)
    add_test(NAME pulse_cli_demo_csv COMMAND pulse demo --iterations 1000 --seed 42 --format csv)
    add_test(NAME pulse_cli_validate COMMAND pulse validate)
    add_test(NAME pulse_cli_rejects_zero_iterations COMMAND pulse demo --iterations 0)
    add_test(NAME pulse_cli_rejects_duplicate_seed COMMAND pulse demo --seed 1 --seed 2)
    add_test(NAME pulse_cli_rejects_unknown_format COMMAND pulse demo --format json)
    set_tests_properties(
        pulse_cli_rejects_zero_iterations
        pulse_cli_rejects_duplicate_seed
        pulse_cli_rejects_unknown_format
        PROPERTIES WILL_FAIL TRUE
    )
endif()

install(TARGETS pulse pulse_core
    EXPORT pulseTargets
    RUNTIME DESTINATION bin
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
    INCLUDES DESTINATION include
)
install(DIRECTORY include/ DESTINATION include)
install(EXPORT pulseTargets
    FILE pulseTargets.cmake
    NAMESPACE PULSE::
    DESTINATION lib/cmake/PULSE
)
