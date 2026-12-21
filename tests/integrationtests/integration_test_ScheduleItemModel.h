#ifndef INTEGRATION_TEST_SCHEDULEITEMMODEL_H_
#define INTEGRATION_TEST_SCHEDULEITEMMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "commonUtilities.h"
#include "ScheduleItemModel.h"
#include "ScheduleItemQueryProcessor.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <chrono>
#include <format>
#include <string>
#include <vector>
class integration_test_ScheduleItemModel : public ScheduleItemModel
{
public:
// Member variables from CoreDBInterface or ModelDBInterface
    using ScheduleItemModel::m_createdTimeStamp;
    using ScheduleItemModel::m_dbConnection;
    using ScheduleItemModel::m_errorMessages;
    using ScheduleItemModel::m_forceException;
    using ScheduleItemModel::m_formatOpts;
    using ScheduleItemModel::m_lastModifiedByUser;
    using ScheduleItemModel::m_lastUpdateTimeStamp;
    using ScheduleItemModel::m_primaryKey;
    using ScheduleItemModel::m_showTimeStamps;
    using ScheduleItemModel::m_unitTest;
    using ScheduleItemModel::m_verboseOutput;
    using ScheduleItemModel::m_modified;
};

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL "1 Sanity Check")
{
    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    integration_test_ScheduleItemModel integrationTestEvent;

    REQUIRE_FALSE(integrationTestEvent.m_unitTest);
    REQUIRE(integrationTestEvent.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestEvent.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestEvent.m_dbConnection.database == "test_ptsdb");
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL"2 Unit Test ScheduleItemModel insertion")
{
    ScheduleItemModel integrationTestEvent;
    std::string todaysDate = std::format("{}", common::getTodaysDate());
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");
    REQUIRE(userOne != nullptr);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.1 ScheduleItemModel insert failure not modified")
    {
        REQUIRE_FALSE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(" not modified!"));
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.2 ScheduleItemModel insert failure already in database")
    {
        integrationTestEvent.setScheduleItemID(1);
        REQUIRE_FALSE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains(" already in Database, use Update!"));
        integrationTestEvent.setScheduleItemID(0);  // reset for additional testing
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.3 ScheduleItemModel insert failure missing required values")
    {
        integrationTestEvent.setPersonal(true); // Not a reuired field, but will change modified to true.
        REQUIRE_FALSE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Title"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Start Time"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("End Time"));

        integrationTestEvent.setUserID(userOne->getUserID());
        REQUIRE_FALSE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE_FALSE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Title"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Start Time"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("End Time"));

        std::string startTime(todaysDate + " 08:15:00");
        integrationTestEvent.setStartDateAndTime(common::constantStringToChronoTimePoint(startTime));
        REQUIRE_FALSE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE_FALSE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE_FALSE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Start Time"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Title"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("End Time"));

        std::string endTime(todaysDate + " 08:29:59");
        integrationTestEvent.setEndDateAndTime(common::constantStringToChronoTimePoint(endTime));
        std::cerr << integrationTestEvent;
        REQUIRE_FALSE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE_FALSE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE_FALSE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Start Time"));
        REQUIRE_FALSE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("End Time"));
        REQUIRE(integrationTestEvent.getAllErrorMessages() == doctest::Contains("Title"));

        ScheduleItemQueryProcessor stringFinder(1);
        std::vector<std::string> testTitles = stringFinder.findEventsForRepeatCompletion();
        REQUIRE_FALSE(testTitles.empty());
        integrationTestEvent.setTitle(testTitles[0]);
        integrationTestEvent.setUserID(userOne->getUserID());
        REQUIRE(integrationTestEvent.insert());
        REQUIRE(integrationTestEvent.getAllErrorMessages().empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.4 ScheduleItemModel update the event")
    {

        ScheduleItemQueryProcessor stringFinder(1);
        ScheduleItemQueryProcessor testEventQueryProcessor(userOne->getUserID());
        ScheduleItemList userOneEvents = testEventQueryProcessor.getUserDaySchedule(common::getTodaysDate());
        REQUIRE_FALSE(userOneEvents.empty());
        std::vector<std::string> testLocations = stringFinder.findLocationsForRepeatCompletion();
        std::string testLocationStr = testLocations.empty()? "Home" : testLocations[0];
        userOneEvents[0]->setLocation(testLocationStr);
        std::cerr << integrationTestEvent;
        REQUIRE(userOneEvents[0]->update());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "2 Test ScheduleItemModel Insert")
{
//    integration_test_ScheduleItemModel integrationTestEvent;

}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "3 Unit Test ScheduleItemModel update")
{
  
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "4 Unit Test ScheduleItemModel delete")
{
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "6 Test ScheduleItemModel save function")
{
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "7 Test Equality Operator")
{
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "9 Test second constructor, the data base side constructor")
{
}

#endif // INTEGRATION_TEST_SCHEDULEITEMMODEL_H_

