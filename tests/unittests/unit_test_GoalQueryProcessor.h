#ifndef UNIT_TEST_GOALQUERYPROCESSOR_H_
#define UNIT_TEST_GOALQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "GoalQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_GoalQueryProcessor : public GoalQueryProcessor
{
public:
    unit_test_GoalQueryProcessor()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using GoalQueryProcessor::m_dbConnection;
    using GoalQueryProcessor::m_errorMessages;
    using GoalQueryProcessor::m_forceError;
    using GoalQueryProcessor::m_forceException;
    using GoalQueryProcessor::m_formatOpts;
    using GoalQueryProcessor::m_listTypeName;
    using GoalQueryProcessor::m_QPmodelName;
    using GoalQueryProcessor::m_selfTest;
    using GoalQueryProcessor::m_showTimeStamps;
    using GoalQueryProcessor::m_stringOnlyResults;
    using GoalQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_GOALQUERY"1 GoalQueryProcessor unit test sanity check.")
{
    unit_test_GoalQueryProcessor unitTestGoalQP;

    REQUIRE_EQ(unitTestGoalQP.getListTypeName(), "UserGoalModelQueryProcessor");

    REQUIRE_EQ(unitTestGoalQP.m_selfTest, true);
}

TEST_CASE(UNIT_TEST_ID_GOALQUERY"2 Test all UserGoalModel query exception handling")
{
    unit_test_GoalQueryProcessor unitTestGoalQP;
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlQuery";

    SUBCASE(UNIT_TEST_ID_GOALQUERY"2.1 GoalQueryProcessor exception test for get goal by goal ID")
    {
        UserGoalModel_shp testGoal = unitTestGoalQP.getGoalById(1);
        REQUIRE(testGoal != nullptr);
        std::string shouldBeEmpty = unitTestGoalQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestGoalQP.m_forceException = true;
        UserGoalModel_shp expectNullPtr = unitTestGoalQP.getGoalById(1);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestGoalQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALQUERY"2.2 GoalQueryProcessor exception test for find goals for a specific user and goal description")
    {
        std::string searchGoalString("Any goal description up to 1023 characters");
        UserGoalModel_shp testGoal = unitTestGoalQP.findGoalByUserIdAndExactDescription(1, searchGoalString);
        REQUIRE(testGoal != nullptr);
        std::string shouldBeEmpty = unitTestGoalQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestGoalQP.m_forceException = true;
        UserGoalModel_shp expectNullPtr = unitTestGoalQP.findGoalByUserIdAndExactDescription(1, searchGoalString);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestGoalQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALQUERY"2.3 GoalQueryProcessor exception test for get all goals for a specific user")
    {
        UserGoalList testEventList = unitTestGoalQP.getAllGoalsForUser(1);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestGoalQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestGoalQP.m_forceException = true;
        UserGoalList emptyList = unitTestGoalQP.getAllGoalsForUser(1);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestGoalQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALQUERY"2.4 GoalQueryProcessor exception test for get all goals for a specific user")
    {
        UserGoalModel testParentGoal;
        testParentGoal.setGoalId(1);
        testParentGoal.setDescription("Any goal description up to 1023 characters");
        testParentGoal.setPriority(1);

        UserGoalList testEventList = unitTestGoalQP.getAllChildrenFromParent(testParentGoal);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestGoalQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestGoalQP.m_forceException = true;
        UserGoalList emptyList = unitTestGoalQP.getAllChildrenFromParent(testParentGoal);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestGoalQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALQUERY"2.5 GoalQueryProcessor exception test for find goals for a specific user and goal description")
    {
        std::string searchGoalString("Any goal description up to 1023 characters");

        UserGoalList testEventList = unitTestGoalQP.findGoalsByUserIdAndSimilarDescription(1, searchGoalString);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestGoalQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestGoalQP.m_forceException = true;
        UserGoalList emptyList = unitTestGoalQP.findGoalsByUserIdAndSimilarDescription(1, searchGoalString);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestGoalQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_GOALQUERYPROCESSOR_H_
