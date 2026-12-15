# Commands for building and running the tests
# unit tests are still being developed
# integration test development has not started yet


add_subdirectory(unittests)

add_executable(integration_tests)

target_include_directories(integration_tests PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)

add_subdirectory(integrationtests)


# Since the shell command runs in the current binary directory we need to copy
# the test database source file to this directory.

file(
    COPY "${CMAKE_SOURCE_DIR}/libdbmodels/sqlscripts/test_ptsdb.sql"
    DESTINATION "${CMAKE_CURRENT_BINARY_DIR}"
)

file(
    COPY "${CMAKE_SOURCE_DIR}/libdbmodels/sqlscripts/AdditionalFunctionalTestData.sql"
    DESTINATION "${CMAKE_CURRENT_BINARY_DIR}"
)

# Add the test database to the database server.
add_test(
    NAME setup_test_env
    COMMAND sh ${CMAKE_SOURCE_DIR}/libdbmodels/sqlscripts/createTestDataBase.sh
)

add_test(
    NAME run_unit_tests
    COMMAND $<TARGET_FILE:unit_tests>  --verbose --time-tests 
)

add_test(
    NAME run_integration_tests
    COMMAND $<TARGET_FILE:integration_tests>  --verbose --time-tests 
)

set_tests_properties(setup_test_env PROPERTIES
    FIXTURES_SETUP my_env_fixture
)

set_tests_properties(run_unit_tests PROPERTIES
    FIXTURES_REQUIRED my_env_fixture
)


