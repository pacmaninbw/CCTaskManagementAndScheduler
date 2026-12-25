#ifndef INTEGRATION_TEST_USERGOALMODEL_H_
#define INTEGRATION_TEST_USERGOALMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "GoalQueryProcessor.h"
#include "UserGoalModel.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <format>
#include <string>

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

static UserGoalList integrationGoals;
TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"2 Test UserGoalModel Insert")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    UserGoalModel goalInsertionTest;

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "2.1 Test UserGoalModel insertion failure path and success")
    {
        REQUIRE_FALSE(goalInsertionTest.insert());
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains(" not modified!"));

        goalInsertionTest.setGoalId(1);
        REQUIRE_FALSE(goalInsertionTest.insert());
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains(" already in Database, use Update!"));
        goalInsertionTest.setGoalId(0);

        goalInsertionTest.setPriority(1); // Priority is not a required field, sets m_modified to true.
        REQUIRE_FALSE(goalInsertionTest.insert());
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains("Description"));

        goalInsertionTest.setUserId(userOne->getUserID());
        REQUIRE_FALSE(goalInsertionTest.insert());
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE_FALSE(goalInsertionTest.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE(goalInsertionTest.getAllErrorMessages() == doctest::Contains("Description"));

        goalInsertionTest.setDescription("A simple test of goal insertion for user one");
        REQUIRE(goalInsertionTest.insert());
        REQUIRE(goalInsertionTest.getAllErrorMessages().empty());

        GoalQueryProcessor goalFinder;
        UserGoalModel_shp isInDatabase = goalFinder.getGoalById(goalInsertionTest.getGoalId());
        REQUIRE(isInDatabase != nullptr);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        bool isEqual = goalInsertionTest == *isInDatabase;
        REQUIRE(isEqual);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "2.2 Insert a bunch of user goals for testing queries, nodify and delete.")
    {
        if (integrationGoals.empty())
        {
            for (std::size_t primaryGoalCount = 0; primaryGoalCount < 2; ++primaryGoalCount)
            {
                UserGoalModel_shp primaryGoal = std::make_shared<UserGoalModel>();
                primaryGoal->setUserId(userOne->getUserID());
                primaryGoal->setDescription(std::format("User {} {} primary goal {}", userOne->getFirstName(), userOne->getLastName(), (primaryGoalCount + 1)));
                primaryGoal->setPriority(1);
                REQUIRE(primaryGoal->insert());
                std::size_t primaryGoalId = primaryGoal->getGoalId();
                integrationGoals.push_back(std::move(primaryGoal));

                for (std::size_t secondaryGoalCount = 0; secondaryGoalCount < 10; ++secondaryGoalCount)
                {
                    UserGoalModel_shp secondaryGoal = std::make_shared<UserGoalModel>();
                    secondaryGoal->setUserId(userOne->getUserID());
                    secondaryGoal->setDescription(std::format("User {} {} secondary goal {}.{}", userOne->getFirstName(), userOne->getLastName(),
                        (primaryGoalCount + 1), (secondaryGoalCount + 1)));
                    secondaryGoal->setPriority(secondaryGoalCount+1);
                    secondaryGoal->setParentID(primaryGoalId);
                    REQUIRE(secondaryGoal->insert());
                    integrationGoals.push_back(std::move(secondaryGoal));
                }
            }
        }
        REQUIRE_FALSE(integrationGoals.empty());
        REQUIRE_EQ(integrationGoals.size(), static_cast<std::size_t>(22));
        GoalQueryProcessor goalFinder;
        UserGoalList allUserOneGoals = goalFinder.getAllGoalsForUser(userOne->getUserID());
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(allUserOneGoals.empty());
        REQUIRE_EQ(allUserOneGoals.size(), integrationGoals.size() + 1);    // add the goal from the first insertion test.
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"3 Unit Test UserGoalModel delete")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");
    std::string searchString;
    searchString = std::format("User {} {} secondary goal 1.1", userOne->getFirstName(), userOne->getLastName());
    GoalQueryProcessor goalFinder;
    UserGoalModel_shp goalToDelete = goalFinder.findGoalByUserIdAndExactDescription(userOne->getUserID(), searchString);
    REQUIRE(goalFinder.getAllErrorMessages().empty());
    REQUIRE(goalToDelete != nullptr);
    REQUIRE(goalToDelete->hide(1));
    UserGoalList allUserOneGoals = goalFinder.getAllGoalsForUser(userOne->getUserID());
    REQUIRE(goalFinder.getAllErrorMessages().empty());
    REQUIRE_FALSE(allUserOneGoals.empty());
    REQUIRE_EQ(allUserOneGoals.size(), integrationGoals.size());
    auto foundDeletedGoal = [&](UserGoalModel_shp item)
    { return item->getGoalId() == goalToDelete->getGoalId(); };
    REQUIRE(std::find_if(allUserOneGoals.begin(), allUserOneGoals.end(), foundDeletedGoal) == allUserOneGoals.end());

    allUserOneGoals.clear();
    REQUIRE(allUserOneGoals.empty());
    searchString = std::format("User {} {} secondary goal 2.1", userOne->getFirstName(), userOne->getLastName());
    goalToDelete = goalFinder.findGoalByUserIdAndExactDescription(userOne->getUserID(), searchString);
    REQUIRE(goalFinder.getAllErrorMessages().empty());
    REQUIRE(goalToDelete != nullptr);
    REQUIRE(goalToDelete->hide(userOne->getUserID()));
    allUserOneGoals = goalFinder.getAllGoalsForUser(userOne->getUserID());
    REQUIRE(goalFinder.getAllErrorMessages().empty());
    REQUIRE_FALSE(allUserOneGoals.empty());
    REQUIRE_LT(allUserOneGoals.size(), integrationGoals.size());
    REQUIRE(std::find_if(allUserOneGoals.begin(), allUserOneGoals.end(), foundDeletedGoal) == allUserOneGoals.end());
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL "4 Unit Test UserGoalModel update")
{
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"6 Test UserGoalModel save function")
{
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"7 Test Equality Operator")
{
}

#endif // INTEGRATION_TEST_USERGOALMODEL_H_

