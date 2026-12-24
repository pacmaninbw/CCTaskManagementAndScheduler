#ifndef INTEGRATION_TEST_TASKMODEL_H_
#define INTEGRATION_TEST_TASKMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "commonUtilities.h"
#include "TaskModel.h"
#include "TaskQueryProcessor.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_TaskModel : public TaskModel
{
public:
    // Member variables from CoreDBInterface or ModelDBInterface
    using TaskModel::m_dbConnection;
    using TaskModel::m_verboseOutput;
    using TaskModel::m_unitTest;
};

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"1 Unit Test TaskModel sanity check")
{
    integration_test_TaskModel integrationTestTaskModel;

    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    REQUIRE_FALSE(integrationTestTaskModel.m_unitTest);
    REQUIRE(integrationTestTaskModel.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestTaskModel.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestTaskModel.m_dbConnection.database == "test_ptsdb");
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"2 Test TaskModel Insert")
{
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"3 Unit Test TaskModel update")
{
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"4 Unit Test TaskModel delete")
{
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"6 Test TaskModel save function")
{
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"7 Test Equality Operator")
{
}

#endif // INTEGRATION_TEST_TASKMODEL_H_

