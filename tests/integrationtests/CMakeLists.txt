# Build the integration tests.

target_sources(integration_tests PRIVATE
    integration_test_dbConnection.h
    integration_test_main.cpp
    integration_test_NoteModel.h
    integration_test_OrganizationModel.h
    integration_test_ScheduleItemModel.h
    integration_test_TaskModel.h
    integration_test_UserGoalModel.h
    integration_test_UserModel.h
)

target_include_directories(integration_tests PRIVATE $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}>)

target_include_directories(integration_tests PRIVATE $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>)

target_compile_options(integration_tests PRIVATE -Wall -Wextra -pedantic -Werror -g -fprofile-arcs -ftest-coverage --coverage -fprofile-update=atomic -pthread -lgcov)

target_compile_features(integration_tests PRIVATE cxx_std_23)

target_link_libraries(integration_tests libdbmodels ${Boost_LIBRARIES} ssl crypto gcov)
