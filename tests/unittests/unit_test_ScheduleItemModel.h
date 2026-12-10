#ifndef UNIT_TEST_SCHEDULEITEMMODEL_H_
#define UNIT_TEST_SCHEDULEITEMMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "ScheduleItemModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_ScheduleItemModel : public ScheduleItemModel
{
public:
    unit_test_ScheduleItemModel()
    {
        m_selfTest = true;
    }
// Member variables from CoreDBInterface or ModelDBInterface
    using ScheduleItemModel::m_primaryKey;
    using ScheduleItemModel::m_errorMessages;
    using ScheduleItemModel::m_dbConnection;
    using ScheduleItemModel::m_verboseOutput;
    using ScheduleItemModel::m_forceError;
    using ScheduleItemModel::m_forceException;
    using ScheduleItemModel::m_selfTest;
    using ScheduleItemModel::m_showTimeStamps;
    using ScheduleItemModel::m_formatOpts;
    using ScheduleItemModel::m_lastModifiedByUser;
    using ScheduleItemModel::m_createdTimeStamp;
    using ScheduleItemModel::m_lastUpdateTimeStamp;
// Members variables from Schedule Item
    using ScheduleItemModel::m_userID;
    using ScheduleItemModel::m_title;
    using ScheduleItemModel::m_startTime;
    using ScheduleItemModel::m_endTime;
    using ScheduleItemModel::m_personal;
    using ScheduleItemModel::m_location;
};

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "1 Unit Test ScheduleItemModel attribute access")
{
    unit_test_ScheduleItemModel unitTestEvent;

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.1 ScheduleItemModel ID access")
    {
        std::size_t testValue = 1;
        unitTestEvent.setScheduleItemID(testValue);
        REQUIRE_EQ(unitTestEvent.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestEvent.getScheduleItemID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestEvent.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestEvent.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestEvent.getCreatedTSValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestEvent.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestEvent.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestEvent.getLastModifiedValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestEvent.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestEvent.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestEvent.getLastModifiedBy(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.5 Get Model Name")
    {
        REQUIRE_EQ(unitTestEvent.getModelName(), "ScheduleItem");
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.6 ScheduleItemModel User ID access")
    {
        std::size_t testValue = 23;
        unitTestEvent.setUserID(testValue);
        REQUIRE_EQ(unitTestEvent.m_userID, testValue);
        REQUIRE_EQ(unitTestEvent.getUserID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.6 ScheduleItemModel title access")
    {
        std::string testValue("Any scheduleItem title up to 127 characters");
        unitTestEvent.setTitle(testValue);
        REQUIRE_EQ(unitTestEvent.m_title, testValue);
        REQUIRE_EQ(unitTestEvent.getTitle(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.7 ScheduleItemModel location access")
    {
        std::string testValue("Any scheduleItem location up to 127 characters");
        unitTestEvent.setLocation(testValue);
        REQUIRE_EQ(unitTestEvent.m_location.value(), testValue);
        REQUIRE_EQ(unitTestEvent.getLocation(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.8 ScheduleItemModel personal access")
    {
        bool testValue = true;
        unitTestEvent.setPersonal(testValue);
        REQUIRE_EQ(unitTestEvent.m_personal, testValue);
        REQUIRE_EQ(unitTestEvent.isPersonal(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.9 ScheduleItemModel start time access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestEvent.setStartDateAndTime(testValue);
        REQUIRE_EQ(unitTestEvent.m_startTime, testValue);
        REQUIRE_EQ(unitTestEvent.getStartTime(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "1.10 ScheduleItemModel end time access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestEvent.setEndDateAndTime(testValue);
        REQUIRE_EQ(unitTestEvent.m_endTime, testValue);
        REQUIRE_EQ(unitTestEvent.getEndTime(), testValue);
    }
}

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "2 Test ScheduleItemModel Insert")
{
    unit_test_ScheduleItemModel unitTestEvent;

    unitTestEvent.setUserID(23);
    unitTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    unitTestEvent.setStartDateAndTime(common::TestTimeStampValue);
    unitTestEvent.setEndDateAndTime(common::TestTimeStampValue);
    unitTestEvent.setLastModifiedBy(1);
    unitTestEvent.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "2.1 Successful insertion")
    {
        bool insertSucceded = unitTestEvent.insert();
        if (!insertSucceded)
        {
            std::cerr << "ScheduleItemModel Insert FAILED!!! " << unitTestEvent.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (unitTestEvent.m_verboseOutput)
    {
        unitTestEvent.m_showTimeStamps = true;
        std::cout << unitTestEvent << std::endl;
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "2.2 Force Exception")
    {
        unitTestEvent.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        unitTestEvent.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestEvent.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestEvent.m_verboseOutput)
        {
            std::cerr << unitTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(UNIT_TEST_ID_EVENTMODEL "2.3 Missing Require Value")
    {
        unitTestEvent.m_forceException = false;
        unitTestEvent.m_primaryKey = 0;
        unitTestEvent.m_title.clear();
        REQUIRE_FALSE(unitTestEvent.insert());
        std::string expectedError = " is missing required values!";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestEvent.m_verboseOutput)
        {
            std::cerr << unitTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "2.4 Already in database")
    {
        unitTestEvent.m_forceException = false;
        unitTestEvent.m_primaryKey = 0;
        unitTestEvent.setScheduleItemID(23);
        REQUIRE_FALSE(unitTestEvent.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestEvent.m_verboseOutput)
        {
            std::cerr << unitTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "2.5 Not modified")
    {
        unitTestEvent.m_forceException = false;
        unitTestEvent.m_primaryKey = 0;
        unitTestEvent.clearModified();
        REQUIRE_FALSE(unitTestEvent.insert());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestEvent.m_verboseOutput)
        {
            std::cerr << unitTestEvent.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "3 Unit Test ScheduleItemModel update")
{
    unit_test_ScheduleItemModel unitTestEvent;

    unitTestEvent.setScheduleItemID(1);
    unitTestEvent.setUserID(23);
    unitTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    unitTestEvent.setLastModifiedBy(1);
    unitTestEvent.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);
    unitTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestEvent.update(), true);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "3.2 Force Exception")
    {
        unitTestEvent.m_forceException = true;
        REQUIRE_FALSE(unitTestEvent.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestEvent.m_verboseOutput)
        {
            std::cerr << unitTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "3.3 Not modified")
    {
        unitTestEvent.m_forceException = false;
        unitTestEvent.clearModified();
        REQUIRE_FALSE(unitTestEvent.update());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestEvent.m_verboseOutput)
        {
            std::cerr << unitTestEvent.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "4 Unit Test ScheduleItemModel delete")
{
    unit_test_ScheduleItemModel unitTestEvent;

    unitTestEvent.setScheduleItemID(1);
    unitTestEvent.setUserID(23);
    unitTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    unitTestEvent.setLastModifiedBy(1);
    unitTestEvent.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestEvent.hide(1), true);
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "4.2 Force Exception")
    {
        unitTestEvent.m_forceException = true;
        REQUIRE_FALSE(unitTestEvent.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "4.3 Not in database")
    {
        unitTestEvent.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestEvent.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "6 Test ScheduleItemModel save function")
{
    unit_test_ScheduleItemModel unitTestEvent;

    unitTestEvent.setUserID(23);
    unitTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    unitTestEvent.setStartDateAndTime(common::TestTimeStampValue);
    unitTestEvent.setEndDateAndTime(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "6.1 Missing Require values")
    {
        unitTestEvent.m_userID = 0;
        REQUIRE_FALSE(unitTestEvent.save());
        std::string expectedError = " is missing required values!";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "6.2 Not Modified")
    {
        unitTestEvent.clearModified();
        REQUIRE_FALSE(unitTestEvent.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(unitTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "6.3 should insert")
    {
        REQUIRE(unitTestEvent.save());
    }

    SUBCASE(UNIT_TEST_ID_EVENTMODEL "6.4 should update")
    {
        unitTestEvent.setScheduleItemID(1);
        REQUIRE(unitTestEvent.save());
    }
}

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "7 Test Equality Operator")
{
    ScheduleItemModel primary;
    ScheduleItemModel other;

    primary.setUserID(23);
    primary.setScheduleItemID(1);
    primary.setTitle("Any scheduleItem title up to 127 characters");
    primary.setStartDateAndTime(common::TestTimeStampValue);
    primary.setEndDateAndTime(common::TestTimeStampValue);
    primary.setLocation("Home Office");
    primary.setCreatedTimeStamp(common::TestTimeStampValue);
    primary.setLastModifiedTimeStamp(common::TestTimeStampValue);

    other = primary;
    bool equality_test = primary == other;
    REQUIRE(equality_test);

    other.setUserID(1);
    equality_test = primary == other;
    REQUIRE_FALSE(equality_test);
}

TEST_CASE(UNIT_TEST_ID_EVENTMODEL "9 Test second constructor, the data base side constructor")
{
    ScheduleItemDbQueryValues existingDataBaseDat;
    existingDataBaseDat.user_id = 23;
    existingDataBaseDat.id_user_schedule_item = 1;
    existingDataBaseDat.title = "Any scheduleItem title up to 127 characters";
    existingDataBaseDat.start_date_time = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.end_date_time = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.created_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    ScheduleItemModel_shp unitTestexistingData = std::make_shared<ScheduleItemModel>(existingDataBaseDat);
    REQUIRE(unitTestexistingData != nullptr);
    REQUIRE_EQ(unitTestexistingData->getUserID(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(unitTestexistingData->getScheduleItemID(), static_cast<std::size_t>(existingDataBaseDat.id_user_schedule_item));
    REQUIRE_EQ(unitTestexistingData->getTitle(), existingDataBaseDat.title);
    REQUIRE_EQ(unitTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.created_timestamp));
    REQUIRE_EQ(unitTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
    REQUIRE_EQ(unitTestexistingData->getStartTime(), common::toChronoTimePoint(existingDataBaseDat.start_date_time));
    REQUIRE_EQ(unitTestexistingData->getEndTime(), common::toChronoTimePoint(existingDataBaseDat.end_date_time));
}

#endif // UNIT_TEST_SCHEDULEITEMMODEL_H_

