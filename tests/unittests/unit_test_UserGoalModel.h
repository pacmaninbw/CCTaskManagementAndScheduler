#ifndef UNIT_TEST_USERGOALMODEL_H_
#define UNIT_TEST_USERGOALMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "UserGoalModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_UserGoalModel : public UserGoalModel
{
public:
    unit_test_UserGoalModel() { m_selfTest = true; };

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

TEST_CASE(UNIT_TEST_ID_GOALMODEL"1 Unit Test UserGoalModel attribute access")
{
    unit_test_UserGoalModel unitTestGoal;

    SUBCASE(UNIT_TEST_ID_GOALMODEL"1.1 UserGoalModel ID access")
    {
        std::size_t testValue = 1;
        unitTestGoal.setGoalId(testValue);
        REQUIRE_EQ(unitTestGoal.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestGoal.getGoalId(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestGoal.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestGoal.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestGoal.getCreatedTSValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestGoal.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestGoal.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestGoal.getLastModifiedValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestGoal.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestGoal.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestGoal.getLastModifiedBy(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"1.5 Get Model Name")
    {
        REQUIRE_EQ(unitTestGoal.getModelName(), "UserGoalModel");
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"1.6 UserGoalModel User ID access")
    {
        std::size_t testValue = 23;
        unitTestGoal.setUserId(testValue);
        REQUIRE_EQ(unitTestGoal.m_userID, testValue);
        REQUIRE_EQ(unitTestGoal.getUserId(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL "1.6 UserGoalModel description access")
    {
        std::string testValue("Any goal description up to 1023 characters");
        unitTestGoal.setDescription(testValue);
        REQUIRE_EQ(unitTestGoal.m_description, testValue);
        REQUIRE_EQ(unitTestGoal.getDescription(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL "1.7 UserGoalModel priority access")
    {
        unsigned int testValue = 1;
        unitTestGoal.setPriority(testValue);
        REQUIRE_EQ(unitTestGoal.m_priority.value(), testValue);
        REQUIRE_EQ(unitTestGoal.getPriority(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL "1.8 UserGoalModel partent goal access")
    {
        std::size_t testValue = 1;
        unitTestGoal.setParentID(testValue);
        REQUIRE_EQ(unitTestGoal.m_parentID.value(), testValue);
        REQUIRE_EQ(unitTestGoal.getParentId(), testValue);
    }
}

TEST_CASE(UNIT_TEST_ID_GOALMODEL"2 Test UserGoalModel Insert")
{
    unit_test_UserGoalModel unitTestGoal;

    unitTestGoal.setUserId(23);
    unitTestGoal.setDescription("Any goal description up to 1023 characters");
    unitTestGoal.setLastModifiedBy(1);
    unitTestGoal.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_GOALMODEL"2.1 Successful insertion")
    {
        bool insertSucceded = unitTestGoal.insert();
        if (!insertSucceded)
        {
            std::cerr << "UserGoalModel Insert FAILED!!! " << unitTestGoal.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (unitTestGoal.m_verboseOutput)
    {
        unitTestGoal.m_showTimeStamps = true;
        std::cout << unitTestGoal << std::endl;
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"2.2 Force Exception")
    {
        unitTestGoal.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        unitTestGoal.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestGoal.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestGoal.m_verboseOutput)
        {
            std::cerr << unitTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(UNIT_TEST_ID_GOALMODEL"2.3 Missing Require Value")
    {
        unitTestGoal.m_forceException = false;
        unitTestGoal.m_primaryKey = 0;
        unitTestGoal.m_description.clear();
        REQUIRE_FALSE(unitTestGoal.insert());
        std::string expectedError = "is missing required values!";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestGoal.m_verboseOutput)
        {
            std::cerr << unitTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"2.4 Already in database")
    {
        unitTestGoal.m_forceException = false;
        unitTestGoal.m_primaryKey = 0;
        unitTestGoal.setGoalId(23);
        REQUIRE_FALSE(unitTestGoal.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestGoal.m_verboseOutput)
        {
            std::cerr << unitTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"2.5 Not modified")
    {
        unitTestGoal.m_forceException = false;
        unitTestGoal.m_primaryKey = 0;
        unitTestGoal.clearModified();
        REQUIRE_FALSE(unitTestGoal.insert());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestGoal.m_verboseOutput)
        {
            std::cerr << unitTestGoal.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_GOALMODEL"3 Unit Test UserGoalModel update")
{
    unit_test_UserGoalModel unitTestGoal;

    unitTestGoal.setGoalId(1);
    unitTestGoal.setUserId(23);
    unitTestGoal.setDescription("Any goal description up to 1023 characters");
    unitTestGoal.setLastModifiedBy(1);
    unitTestGoal.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);
    unitTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_GOALMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestGoal.update(), true);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"3.2 Force Exception")
    {
        unitTestGoal.m_forceException = true;
        REQUIRE_FALSE(unitTestGoal.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestGoal.m_verboseOutput)
        {
            std::cerr << unitTestGoal.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"3.3 Not modified")
    {
        unitTestGoal.m_forceException = false;
        unitTestGoal.clearModified();
        REQUIRE_FALSE(unitTestGoal.update());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestGoal.m_verboseOutput)
        {
            std::cerr << unitTestGoal.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_GOALMODEL"4 Unit Test UserGoalModel delete")
{
    unit_test_UserGoalModel unitTestGoal;

    unitTestGoal.setGoalId(1);
    unitTestGoal.setUserId(23);
    unitTestGoal.setDescription("Any goal description up to 1023 characters");
    unitTestGoal.setLastModifiedBy(1);
    unitTestGoal.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestGoal.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_GOALMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestGoal.hide(1), true);
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"4.2 Force Exception")
    {
        unitTestGoal.m_forceException = true;
        REQUIRE_FALSE(unitTestGoal.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"4.3 Not in database")
    {
        unitTestGoal.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestGoal.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(UNIT_TEST_ID_GOALMODEL"6 Test UserGoalModel save function")
{
    unit_test_UserGoalModel unitTestGoal;

    unitTestGoal.setUserId(23);
    unitTestGoal.setDescription("Any goal description up to 1023 characters");

    SUBCASE(UNIT_TEST_ID_GOALMODEL"6.1 Missing Require values")
    {
        unitTestGoal.m_userID = 0;
        REQUIRE_FALSE(unitTestGoal.save());
        std::string expectedError = "UserGoalModel is missing required values!";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"6.2 Not Modified")
    {
        unitTestGoal.clearModified();
        REQUIRE_FALSE(unitTestGoal.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(unitTestGoal.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"6.3 should insert")
    {
        REQUIRE(unitTestGoal.save());
    }

    SUBCASE(UNIT_TEST_ID_GOALMODEL"6.4 should update")
    {
        unitTestGoal.setGoalId(1);
        REQUIRE(unitTestGoal.save());
    }
}

TEST_CASE(UNIT_TEST_ID_GOALMODEL"7 Test Equality Operator")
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

TEST_CASE(UNIT_TEST_ID_GOALMODEL"9 Test second constructor, the data base side constructor")
{
    GoalDbQueryValues existingDataBaseDat;
    existingDataBaseDat.user_id = 23;
    existingDataBaseDat.id_user_goals = 1;
    existingDataBaseDat.description = "Any goal description up to 1023 characters";
    existingDataBaseDat.creation_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    UserGoalModel_shp unitTestexistingData = std::make_shared<UserGoalModel>(existingDataBaseDat);
    REQUIRE(unitTestexistingData != nullptr);
    REQUIRE_EQ(unitTestexistingData->getUserId(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(unitTestexistingData->getGoalId(), static_cast<std::size_t>(existingDataBaseDat.id_user_goals));
    REQUIRE_EQ(unitTestexistingData->getDescription(), existingDataBaseDat.description);
    REQUIRE_EQ(unitTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.creation_timestamp));
    REQUIRE_EQ(unitTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
}
#endif // UNIT_TEST_USERGOALMODEL_H_

