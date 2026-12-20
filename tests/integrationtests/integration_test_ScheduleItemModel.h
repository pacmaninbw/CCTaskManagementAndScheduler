#ifndef INTEGRATION_TEST_SCHEDULEITEMMODEL_H_
#define INTEGRATION_TEST_SCHEDULEITEMMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "ScheduleItemModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_ScheduleItemModel : public ScheduleItemModel
{
public:
    integration_test_ScheduleItemModel()
    {
        m_unitTest = true;
    }
// Member variables from CoreDBInterface or ModelDBInterface
    using ScheduleItemModel::m_primaryKey;
    using ScheduleItemModel::m_errorMessages;
    using ScheduleItemModel::m_dbConnection;
    using ScheduleItemModel::m_verboseOutput;
    using ScheduleItemModel::m_forceError;
    using ScheduleItemModel::m_forceException;
    using ScheduleItemModel::m_unitTest;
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

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "1 Unit Test ScheduleItemModel attribute access")
{
    integration_test_ScheduleItemModel integrationTestEvent;

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.1 ScheduleItemModel ID access")
    {
        std::size_t testValue = 1;
        integrationTestEvent.setScheduleItemID(testValue);
        REQUIRE_EQ(integrationTestEvent.m_primaryKey, testValue);
        REQUIRE_EQ(integrationTestEvent.getScheduleItemID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestEvent.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestEvent.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestEvent.getCreatedTSValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestEvent.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestEvent.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestEvent.getLastModifiedValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        integrationTestEvent.setLastModifiedBy(testValue);
        REQUIRE_EQ(integrationTestEvent.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(integrationTestEvent.getLastModifiedBy(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.5 Get Model Name")
    {
        REQUIRE_EQ(integrationTestEvent.getModelName(), "ScheduleItem");
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.6 ScheduleItemModel User ID access")
    {
        std::size_t testValue = 23;
        integrationTestEvent.setUserID(testValue);
        REQUIRE_EQ(integrationTestEvent.m_userID, testValue);
        REQUIRE_EQ(integrationTestEvent.getUserID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.6 ScheduleItemModel title access")
    {
        std::string testValue("Any scheduleItem title up to 127 characters");
        integrationTestEvent.setTitle(testValue);
        REQUIRE_EQ(integrationTestEvent.m_title, testValue);
        REQUIRE_EQ(integrationTestEvent.getTitle(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.7 ScheduleItemModel location access")
    {
        std::string testValue("Any scheduleItem location up to 127 characters");
        integrationTestEvent.setLocation(testValue);
        REQUIRE_EQ(integrationTestEvent.m_location.value(), testValue);
        REQUIRE_EQ(integrationTestEvent.getLocation(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.8 ScheduleItemModel personal access")
    {
        bool testValue = true;
        integrationTestEvent.setPersonal(testValue);
        REQUIRE_EQ(integrationTestEvent.m_personal, testValue);
        REQUIRE_EQ(integrationTestEvent.isPersonal(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.9 ScheduleItemModel start time access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestEvent.setStartDateAndTime(testValue);
        REQUIRE_EQ(integrationTestEvent.m_startTime, testValue);
        REQUIRE_EQ(integrationTestEvent.getStartTime(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.10 ScheduleItemModel end time access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestEvent.setEndDateAndTime(testValue);
        REQUIRE_EQ(integrationTestEvent.m_endTime, testValue);
        REQUIRE_EQ(integrationTestEvent.getEndTime(), testValue);
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "2 Test ScheduleItemModel Insert")
{
    integration_test_ScheduleItemModel integrationTestEvent;

    integrationTestEvent.setUserID(23);
    integrationTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    integrationTestEvent.setStartDateAndTime(common::TestTimeStampValue);
    integrationTestEvent.setEndDateAndTime(common::TestTimeStampValue);
    integrationTestEvent.setLastModifiedBy(1);
    integrationTestEvent.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "2.1 Successful insertion")
    {
        bool insertSucceded = integrationTestEvent.insert();
        if (!insertSucceded)
        {
            std::cerr << "ScheduleItemModel Insert FAILED!!! " << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (integrationTestEvent.m_verboseOutput)
    {
        integrationTestEvent.m_showTimeStamps = true;
        std::cout << integrationTestEvent << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "2.2 Force Exception")
    {
        integrationTestEvent.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        integrationTestEvent.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestEvent.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestEvent.m_verboseOutput)
        {
            std::cerr << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "2.3 Missing Require Value")
    {
        integrationTestEvent.m_forceException = false;
        integrationTestEvent.m_primaryKey = 0;
        integrationTestEvent.m_title.clear();
        REQUIRE_FALSE(integrationTestEvent.insert());
        std::string expectedError = " is missing required values!";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestEvent.m_verboseOutput)
        {
            std::cerr << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "2.4 Already in database")
    {
        integrationTestEvent.m_forceException = false;
        integrationTestEvent.m_primaryKey = 0;
        integrationTestEvent.setScheduleItemID(23);
        REQUIRE_FALSE(integrationTestEvent.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestEvent.m_verboseOutput)
        {
            std::cerr << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "2.5 Not modified")
    {
        integrationTestEvent.m_forceException = false;
        integrationTestEvent.m_primaryKey = 0;
        integrationTestEvent.clearModified();
        REQUIRE_FALSE(integrationTestEvent.insert());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestEvent.m_verboseOutput)
        {
            std::cerr << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "3 Unit Test ScheduleItemModel update")
{
    integration_test_ScheduleItemModel integrationTestEvent;

    integrationTestEvent.setScheduleItemID(1);
    integrationTestEvent.setUserID(23);
    integrationTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    integrationTestEvent.setLastModifiedBy(1);
    integrationTestEvent.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);
    integrationTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestEvent.update(), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.2 Force Exception")
    {
        integrationTestEvent.m_forceException = true;
        REQUIRE_FALSE(integrationTestEvent.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestEvent.m_verboseOutput)
        {
            std::cerr << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.3 Not modified")
    {
        integrationTestEvent.m_forceException = false;
        integrationTestEvent.clearModified();
        REQUIRE_FALSE(integrationTestEvent.update());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestEvent.m_verboseOutput)
        {
            std::cerr << integrationTestEvent.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "4 Unit Test ScheduleItemModel delete")
{
    integration_test_ScheduleItemModel integrationTestEvent;

    integrationTestEvent.setScheduleItemID(1);
    integrationTestEvent.setUserID(23);
    integrationTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    integrationTestEvent.setLastModifiedBy(1);
    integrationTestEvent.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestEvent.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "4.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestEvent.hide(1), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "4.2 Force Exception")
    {
        integrationTestEvent.m_forceException = true;
        REQUIRE_FALSE(integrationTestEvent.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "4.3 Not in database")
    {
        integrationTestEvent.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestEvent.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "6 Test ScheduleItemModel save function")
{
    integration_test_ScheduleItemModel integrationTestEvent;

    integrationTestEvent.setUserID(23);
    integrationTestEvent.setTitle("Any scheduleItem title up to 127 characters");
    integrationTestEvent.setStartDateAndTime(common::TestTimeStampValue);
    integrationTestEvent.setEndDateAndTime(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "6.1 Missing Require values")
    {
        integrationTestEvent.m_userID = 0;
        REQUIRE_FALSE(integrationTestEvent.save());
        std::string expectedError = " is missing required values!";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "6.2 Not Modified")
    {
        integrationTestEvent.clearModified();
        REQUIRE_FALSE(integrationTestEvent.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "6.3 should insert")
    {
        REQUIRE(integrationTestEvent.save());
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "6.4 should update")
    {
        integrationTestEvent.setScheduleItemID(1);
        REQUIRE(integrationTestEvent.save());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "7 Test Equality Operator")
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

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "9 Test second constructor, the data base side constructor")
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

    ScheduleItemModel_shp integrationTestexistingData = std::make_shared<ScheduleItemModel>(existingDataBaseDat);
    REQUIRE(integrationTestexistingData != nullptr);
    REQUIRE_EQ(integrationTestexistingData->getUserID(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(integrationTestexistingData->getScheduleItemID(), static_cast<std::size_t>(existingDataBaseDat.id_user_schedule_item));
    REQUIRE_EQ(integrationTestexistingData->getTitle(), existingDataBaseDat.title);
    REQUIRE_EQ(integrationTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.created_timestamp));
    REQUIRE_EQ(integrationTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
    REQUIRE_EQ(integrationTestexistingData->getStartTime(), common::toChronoTimePoint(existingDataBaseDat.start_date_time));
    REQUIRE_EQ(integrationTestexistingData->getEndTime(), common::toChronoTimePoint(existingDataBaseDat.end_date_time));
}

#endif // INTEGRATION_TEST_SCHEDULEITEMMODEL_H_

