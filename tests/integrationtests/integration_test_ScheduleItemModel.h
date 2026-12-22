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

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "3 Test ScheduleItemModel Queries")
{
    ScheduleItemQueryProcessor stringFinder(1);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.1 Test ScheduleItemModel get all title strings for user 1")
    {
        std::vector<std::string> testTitles = stringFinder.findEventsForRepeatCompletion();
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(testTitles.empty());
        REQUIRE_GT(testTitles.size(), static_cast<std::size_t>(1));
        std::cout << "Number of unique titles found for user 1:" << testTitles.size() << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.2 Test ScheduleItemModel get all location strings for user 1")
    {
        std::vector<std::string> testLocations = stringFinder.findLocationsForRepeatCompletion();
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(testLocations.empty());
        REQUIRE_GT(testLocations.size(), static_cast<std::size_t>(1));
        std::cout << "Number of unique locations found for user 1:" << testLocations.size() << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.3 Test ScheduleItemModel get day schedule for user 1")
    {
        ScheduleItemList testEvents = stringFinder.getUserDaySchedule(common::constantStringToChronoDate("2026-02-05"));
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(testEvents.empty());
        REQUIRE_GT(testEvents.size(), static_cast<std::size_t>(1));
        std::cout << "Number of events found for user 1:" << testEvents.size() << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.4 Test ScheduleItemModel event by title and date range")
    {
        std::chrono::year_month_day startRange = common::constantStringToChronoDate("2026-02-05");
        std::chrono::year_month_day endRange = common::getTodaysDate();
        ScheduleItemList testEvents = stringFinder.findUserScheduleItemsByContentAndDateRange("Check v", startRange, endRange);
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(testEvents.empty());
        REQUIRE_GT(testEvents.size(), static_cast<std::size_t>(1));
        std::cout << "Number of events found for user 1:" << testEvents.size() << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.5 Test ScheduleItemModel unique events by title ")
    {
        std::vector<std::string> testEvents = stringFinder.findEventSToRepeat("Check v");
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(testEvents.empty());
        std::cout << "Number of events found for user 1:" << testEvents.size() << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "3.6 Test ScheduleItemModel get event by event ID")
    {
        ScheduleItemModel_shp testevent = stringFinder.getScheduleItemById(512);
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE(testevent != nullptr);
        std::cout << *testevent;
    }
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "4 Test ScheduleItemModel delete")
{
    ScheduleItemQueryProcessor stringFinder(1);

    ScheduleItemModel_shp testevent = stringFinder.getScheduleItemById(512);
    REQUIRE(stringFinder.getAllErrorMessages().empty());
    REQUIRE(testevent != nullptr);

    REQUIRE(testevent->hide(1));
    REQUIRE(testevent->isDeleted());

    ScheduleItemModel_shp checkdb = stringFinder.getScheduleItemById(512);
    std::cerr << stringFinder.getAllErrorMessages() << std::endl;
    REQUIRE(stringFinder.getAllErrorMessages() == doctest::Contains("ScheduleItem not found!"));
    REQUIRE(checkdb == nullptr);
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "6 No titles or locations found")
{
    ScheduleItemQueryProcessor stringFinder(6);

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "6.1 Test ScheduleItemModel get all title strings for user 6 should be none")
    {
        std::vector<std::string> testTitles = stringFinder.findEventsForRepeatCompletion();
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE(testTitles.empty());
        REQUIRE_EQ(testTitles.size(), static_cast<std::size_t>(0));
    }

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "6.2 Test ScheduleItemModel get all location strings for user 6 should be none")
    {
        std::vector<std::string> testTitles = stringFinder.findLocationsForRepeatCompletion();
        REQUIRE(stringFinder.getAllErrorMessages().empty());
        REQUIRE(testTitles.empty());
        REQUIRE_EQ(testTitles.size(), static_cast<std::size_t>(0));
    }
}

#endif // INTEGRATION_TEST_SCHEDULEITEMMODEL_H_
