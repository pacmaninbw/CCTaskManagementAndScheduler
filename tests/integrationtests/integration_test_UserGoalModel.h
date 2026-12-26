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
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    GoalQueryProcessor goalFinder;
    std::string searchString("A simple test of goal insertion for user one");

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "4.1 Unit Test UserGoalModel update failure path and success")
    {
        UserGoalModel_shp userOneGoal1 = goalFinder.findGoalByUserIdAndExactDescription(userOne->getUserID(), searchString);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE(userOneGoal1 != nullptr);

        REQUIRE_FALSE(userOneGoal1->update());
        REQUIRE_FALSE(userOneGoal1->getAllErrorMessages().empty());
        REQUIRE(userOneGoal1->getAllErrorMessages() == doctest::Contains(" not modified!"));

        std::size_t tempGoalId = userOneGoal1->getGoalId();
        userOneGoal1->setGoalId(0);
        REQUIRE_FALSE(userOneGoal1->update());
        REQUIRE_FALSE(userOneGoal1->getAllErrorMessages().empty());
        REQUIRE(userOneGoal1->getAllErrorMessages() == doctest::Contains(" not in Database, use Insert!"));

        userOneGoal1->setGoalId(tempGoalId);
        userOneGoal1->setPriority(25);
        userOneGoal1->setDescription("This user goal has been updated");
        REQUIRE(userOneGoal1->update());
        REQUIRE(userOneGoal1->getAllErrorMessages().empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "4.2 Unit Test UserGoalModel experiment with multiple updates")
    {
        searchString = std::format("User {} {} secondary goal 1.", userOne->getFirstName(), userOne->getLastName());
        UserGoalList goalsToModify1 = goalFinder.findGoalsByUserIdAndSimilarDescription(userOne->getUserID(), searchString);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(goalsToModify1.empty());

        for (auto goalToModify: goalsToModify1)
        {
            unsigned int newPriority = goalToModify->getPriority() - 1;
            goalToModify->setPriority(newPriority);
            goalToModify->setDescription(std::format("User {} {} secondary goal 1.{}, priority changed", userOne->getFirstName(), userOne->getLastName(), newPriority));
            REQUIRE(goalToModify->update());
            REQUIRE(goalToModify->getAllErrorMessages().empty());
        }

        searchString = std::format("User {} {} secondary goal 2.", userOne->getFirstName(), userOne->getLastName());
        UserGoalList goalsToModify2 = goalFinder.findGoalsByUserIdAndSimilarDescription(userOne->getUserID(), searchString);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(goalsToModify2.empty());

        for (auto goalToModify : goalsToModify2)
        {
            unsigned int newPriority = goalToModify->getPriority() - 1;
            goalToModify->setPriority(newPriority);
            goalToModify->setDescription(std::format("User {} {} secondary goal 2.{}, priority changed", userOne->getFirstName(), userOne->getLastName(), newPriority));
            REQUIRE(goalToModify->update());
            REQUIRE(goalToModify->getAllErrorMessages().empty());
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"5 Test all UserGoalModel queries")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    GoalQueryProcessor goalFinder;
    std::string searchString("This user goal has been updated");

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"5.1 Test all UserGoalModel find goal by user id and description, then find it by goal id, test equality")
    {
        UserGoalModel_shp testGoalControl = goalFinder.findGoalByUserIdAndExactDescription(userOne->getUserID(), searchString);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE(testGoalControl != nullptr);

        UserGoalModel_shp foundById = goalFinder.getGoalById(testGoalControl->getGoalId());
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE(foundById != nullptr);
        bool areEqual = *testGoalControl == *foundById;
        REQUIRE(areEqual);

        foundById->setUserId(foundById->getUserId() + 1);
        areEqual = *testGoalControl == *foundById;
        REQUIRE_FALSE(areEqual);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL
        "5.2 Test get all goals from user one where the description"
        " contains primary goal, then for each primary goal get all children")
    {
        searchString = " primary goal ";
        UserGoalList parentGoals = goalFinder.findGoalsByUserIdAndSimilarDescription(userOne->getUserID(), searchString);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(parentGoals.empty());
        REQUIRE_EQ(parentGoals.size(), static_cast<std::size_t>(2));

        UserGoalList parent1Children = goalFinder.getAllChildrenFromParent(*parentGoals[0]);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(parent1Children.empty());
        REQUIRE_EQ(parent1Children.size(), static_cast<std::size_t>(9));

        UserGoalList parent2Children = goalFinder.getAllChildrenFromParent(*parentGoals[1]);
        REQUIRE(goalFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(parent2Children.empty());
        REQUIRE_EQ(parent2Children.size(), static_cast<std::size_t>(9));
    }
}

#endif // INTEGRATION_TEST_USERGOALMODEL_H_

