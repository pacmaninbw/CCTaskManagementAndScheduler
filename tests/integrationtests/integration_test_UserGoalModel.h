#ifndef INTEGRATION_TEST_USERGOALMODEL_H_
#define INTEGRATION_TEST_USERGOALMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "UserGoalModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_UserGoalModel : public UserGoalModel
{
public:
    integration_test_UserGoalModel() { m_selfTest = true; };

    // Member variables from CoreDBInterface or ModelDBInterface
    using UserGoalModel::m_createdTimeStamp;
    using UserGoalModel::m_dbConnection;
    using UserGoalModel::m_errorMessages;
    using UserGoalModel::m_forceError;
    using UserGoalModel::m_forceException;
    using UserGoalModel::m_formatOpts;
    using UserGoalModel::m_lastModifiedByUser;
    using UserGoalModel::m_lastUpdateTimeStamp;
    using UserGoalModel::m_primaryKey;
    using UserGoalModel::m_selfTest;
    using UserGoalModel::m_showTimeStamps;
    using UserGoalModel::m_verboseOutput;

    // Member variables from UserGoalModel Model
    using UserGoalModel::m_description;
    using UserGoalModel::m_parentID;
    using UserGoalModel::m_priority;
    using UserGoalModel::m_userID;
};

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"1 Unit Test UserGoalModel attribute access")
{
    integration_test_UserGoalModel integrationTestGoal;

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"1.1 UserGoalModel ID access")
    {
        std::size_t testValue = 1;
        integrationTestGoal.setGoalId(testValue);
        REQUIRE_EQ(integrationTestGoal.m_primaryKey, testValue);
        REQUIRE_EQ(integrationTestGoal.getGoalId(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestGoal.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestGoal.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestGoal.getCreatedTSValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestGoal.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestGoal.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestGoal.getLastModifiedValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        integrationTestGoal.setLastModifiedBy(testValue);
        REQUIRE_EQ(integrationTestGoal.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(integrationTestGoal.getLastModifiedBy(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"1.5 Get Model Name")
    {
        REQUIRE_EQ(integrationTestGoal.getModelName(), "UserGoalModel");
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"1.6 UserGoalModel User ID access")
    {
        std::size_t testValue = 23;
        integrationTestGoal.setUserId(testValue);
        REQUIRE_EQ(integrationTestGoal.m_userID, testValue);
        REQUIRE_EQ(integrationTestGoal.getUserId(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "1.6 UserGoalModel description access")
    {
        std::string testValue("Any goal description up to 1023 characters");
        integrationTestGoal.setDescription(testValue);
        REQUIRE_EQ(integrationTestGoal.m_description, testValue);
        REQUIRE_EQ(integrationTestGoal.getDescription(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "1.7 UserGoalModel priority access")
    {
        unsigned int testValue = 1;
        integrationTestGoal.setPriority(testValue);
        REQUIRE_EQ(integrationTestGoal.m_priority.value(), testValue);
        REQUIRE_EQ(integrationTestGoal.getPriority(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL "1.8 UserGoalModel partent goal access")
    {
        std::size_t testValue = 1;
        integrationTestGoal.setParentID(testValue);
        REQUIRE_EQ(integrationTestGoal.m_parentID.value(), testValue);
        REQUIRE_EQ(integrationTestGoal.getParentId(), testValue);
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"2 Test UserGoalModel Insert")
{
    integration_test_UserGoalModel integrationTestGoal;

    integrationTestGoal.setUserId(23);
    integrationTestGoal.setDescription("Any goal description up to 1023 characters");
    integrationTestGoal.setLastModifiedBy(1);
    integrationTestGoal.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"2.1 Successful insertion")
    {
        bool insertSucceded = integrationTestGoal.insert();
        if (!insertSucceded)
        {
            std::cerr << "UserGoalModel Insert FAILED!!! " << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (integrationTestGoal.m_verboseOutput)
    {
        integrationTestGoal.m_showTimeStamps = true;
        std::cout << integrationTestGoal << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"2.2 Force Exception")
    {
        integrationTestGoal.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        integrationTestGoal.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestGoal.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestGoal.m_verboseOutput)
        {
            std::cerr << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"2.3 Missing Require Value")
    {
        integrationTestGoal.m_forceException = false;
        integrationTestGoal.m_primaryKey = 0;
        integrationTestGoal.m_description.clear();
        REQUIRE_FALSE(integrationTestGoal.insert());
        std::string expectedError = "is missing required values!";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestGoal.m_verboseOutput)
        {
            std::cerr << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"2.4 Already in database")
    {
        integrationTestGoal.m_forceException = false;
        integrationTestGoal.m_primaryKey = 0;
        integrationTestGoal.setGoalId(23);
        REQUIRE_FALSE(integrationTestGoal.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestGoal.m_verboseOutput)
        {
            std::cerr << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"2.5 Not modified")
    {
        integrationTestGoal.m_forceException = false;
        integrationTestGoal.m_primaryKey = 0;
        integrationTestGoal.clearModified();
        REQUIRE_FALSE(integrationTestGoal.insert());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestGoal.m_verboseOutput)
        {
            std::cerr << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"3 Unit Test UserGoalModel update")
{
    integration_test_UserGoalModel integrationTestGoal;

    integrationTestGoal.setGoalId(1);
    integrationTestGoal.setUserId(23);
    integrationTestGoal.setDescription("Any goal description up to 1023 characters");
    integrationTestGoal.setLastModifiedBy(1);
    integrationTestGoal.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);
    integrationTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestGoal.update(), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"3.2 Force Exception")
    {
        integrationTestGoal.m_forceException = true;
        REQUIRE_FALSE(integrationTestGoal.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestGoal.m_verboseOutput)
        {
            std::cerr << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"3.3 Not modified")
    {
        integrationTestGoal.m_forceException = false;
        integrationTestGoal.clearModified();
        REQUIRE_FALSE(integrationTestGoal.update());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestGoal.m_verboseOutput)
        {
            std::cerr << integrationTestGoal.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"4 Unit Test UserGoalModel delete")
{
    integration_test_UserGoalModel integrationTestGoal;

    integrationTestGoal.setGoalId(1);
    integrationTestGoal.setUserId(23);
    integrationTestGoal.setDescription("Any goal description up to 1023 characters");
    integrationTestGoal.setLastModifiedBy(1);
    integrationTestGoal.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestGoal.hide(1), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"4.2 Force Exception")
    {
        integrationTestGoal.m_forceException = true;
        REQUIRE_FALSE(integrationTestGoal.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"4.3 Not in database")
    {
        integrationTestGoal.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestGoal.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"6 Test UserGoalModel save function")
{
    integration_test_UserGoalModel integrationTestGoal;

    integrationTestGoal.setUserId(23);
    integrationTestGoal.setDescription("Any goal description up to 1023 characters");

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"6.1 Missing Require values")
    {
        integrationTestGoal.m_userID = 0;
        REQUIRE_FALSE(integrationTestGoal.save());
        std::string expectedError = "UserGoalModel is missing required values!";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"6.2 Not Modified")
    {
        integrationTestGoal.clearModified();
        REQUIRE_FALSE(integrationTestGoal.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(integrationTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"6.3 should insert")
    {
        REQUIRE(integrationTestGoal.save());
    }

    SUBCASE(INTEGRATION_TEST_ID_GOALMODEL"6.4 should update")
    {
        integrationTestGoal.setGoalId(1);
        REQUIRE(integrationTestGoal.save());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"7 Test Equality Operator")
{
    UserGoalModel primary;
    UserGoalModel other;

    primary.setUserId(23);
    primary.setGoalId(1);
    primary.setDescription("Any goal description up to 1023 characters");
    primary.setCreatedTimeStamp(common::TestTimeStampValue);
    primary.setLastModifiedTimeStamp(common::TestTimeStampValue);

    other = primary;
    bool equality_test = primary == other;
    REQUIRE(equality_test);

    other.setUserId(1);
    equality_test = primary == other;
    REQUIRE_FALSE(equality_test);
}

TEST_CASE(INTEGRATION_TEST_ID_GOALMODEL"9 Test second constructor, the data base side constructor")
{
    GoalDbQueryValues existingDataBaseDat;
    existingDataBaseDat.user_id = 23;
    existingDataBaseDat.id_user_goals = 1;
    existingDataBaseDat.description = "Any goal description up to 1023 characters";
    existingDataBaseDat.creation_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    UserGoalModel_shp integrationTestexistingData = std::make_shared<UserGoalModel>(existingDataBaseDat);
    REQUIRE(integrationTestexistingData != nullptr);
    REQUIRE_EQ(integrationTestexistingData->getUserId(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(integrationTestexistingData->getGoalId(), static_cast<std::size_t>(existingDataBaseDat.id_user_goals));
    REQUIRE_EQ(integrationTestexistingData->getDescription(), existingDataBaseDat.description);
    REQUIRE_EQ(integrationTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.creation_timestamp));
    REQUIRE_EQ(integrationTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
}
#endif // INTEGRATION_TEST_USERGOALMODEL_H_

