#ifndef INTEGRATION_TEST_USERGOALMODEL_H_
#define INTEGRATION_TEST_USERGOALMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "UserGoalModel.h"
#include "GoalQueryProcessor.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_UserGoalModel : public UserGoalModel
{
public:
    // Member variables from CoreDBInterface or ModelDBInterface
    using UserGoalModel::m_dbConnection;
    using UserGoalModel::m_unitTest;
};

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"1 Unit Test UserGoalModel sanity check")
{
    integration_test_UserGoalModel integrationTestGoal;

    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    REQUIRE_FALSE(integrationTestGoal.m_unitTest);
    REQUIRE(integrationTestGoal.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestGoal.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestGoal.m_dbConnection.database == "test_ptsdb");
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"2 Test UserGoalModel Insert")
{
}


TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"3 Unit Test UserGoalModel update")
{
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"4 Unit Test UserGoalModel delete")
{
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"6 Test UserGoalModel save function")
{
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"7 Test Equality Operator")
{
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"9 Test second constructor, the data base side constructor")
{
}

#endif // INTEGRATION_TEST_USERGOALMODEL_H_

