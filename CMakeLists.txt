#
# Build and test the MyDayPlanner application
#
# Each subdirectory contains a CMakeLists.txt file that adds the necessary files
# to the proper target and adds that directory to the target include files.
#
# Failed unit tests or failed integration tests should stop the build for the
# application

cmake_minimum_required(VERSION 4.5)

project(MyDayPlanner
	VERSION 0.1.0
	DESCRIPTION "An app for planning day to day activities, tracking tasks and maintaining a journal."
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(POLICY CMP0167)
    cmake_policy(SET CMP0167 NEW)
endif()

find_package(Boost 1.87.0 REQUIRED COMPONENTS system charconv program_options)

# The library and the unit tests for the library do not depend on Qt
# This is an optimization of the build process and disc space. The library
# and the unit tests do depend on doctest and the boost libraries.

add_library(libdbmodels STATIC)
# add_library(${PROJECT_NAME}::libdbmodels ALIAS libdbmodels)

add_subdirectory(libdbmodels)

list(APPEND CMAKE_CTEST_ARGUMENTS "--output-on-failure")
include(CTest)
enable_testing()

add_executable(unit_tests)

add_executable(integration_tests)

add_subdirectory(tests)

# Run the unit tests prior to building the application, there is no need to
# build the application if the unit tests fail.
add_custom_target(run_tests ALL
    COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure --stop-on-failure
    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS unit_tests integration_tests
)

file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/TestCoverage")

find_program(LCOV_PATH lcov REQUIRED)

find_program(GENHTML_PATH genhtml REQUIRED)

# Generate a test coverage report for the tests
# The CTest test coverage does not provide the granularity to improve test coverage.
# TOTO make this unit_test_coverage run only in debug mode.
add_custom_target(unit_test_coverage ALL
    COMMAND ${LCOV_PATH} --directory ${CMAKE_BINARY_DIR}/TestCoverage --zerocounters

    COMMAND ${LCOV_PATH} --directory ${CMAKE_BINARY_DIR} --capture --output-file ${CMAKE_BINARY_DIR}/TestCoverage/unit_test_coverage.info

    COMMAND ${LCOV_PATH} --remove ${CMAKE_BINARY_DIR}/TestCoverage/unit_test_coverage.info '/usr/include/*' '*/boost/*' '*/unittests/*' '*/integrationtests/*' '*/doctest.h' --output-file ${CMAKE_BINARY_DIR}/TestCoverage/unit_test_coverage.info

    COMMAND ${GENHTML_PATH} ${CMAKE_BINARY_DIR}/TestCoverage/unit_test_coverage.info --output-directory ${CMAKE_BINARY_DIR}/TestCoverage

    WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
    DEPENDS run_tests
    COMMENT "Generating lcov HTML report..."
)

# Now that the library and unit test are built we can turn on Qt mocking and
# build the application
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets Core)

find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets Core)

qt_add_executable(${PROJECT_NAME})

add_dependencies(${PROJECT_NAME} run_tests)

add_subdirectory(app)

