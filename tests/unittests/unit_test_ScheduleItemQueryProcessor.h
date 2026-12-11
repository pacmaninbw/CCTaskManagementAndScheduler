#ifndef UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_
#define UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "ScheduleItemQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_ScheduleItemQueryProcessor : public ScheduleItemQueryProcessor
{
public:
    unit_test_ScheduleItemQueryProcessor() : ScheduleItemQueryProcessor(1)
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using ScheduleItemQueryProcessor::m_dbConnection;
    using ScheduleItemQueryProcessor::m_errorMessages;
    using ScheduleItemQueryProcessor::m_forceError;
    using ScheduleItemQueryProcessor::m_forceException;
    using ScheduleItemQueryProcessor::m_formatOpts;
    using ScheduleItemQueryProcessor::m_listTypeName;
    using ScheduleItemQueryProcessor::m_QPmodelName;
    using ScheduleItemQueryProcessor::m_selfTest;
    using ScheduleItemQueryProcessor::m_showTimeStamps;
    using ScheduleItemQueryProcessor::m_stringOnlyResults;
    using ScheduleItemQueryProcessor::m_verboseOutput;
    // Member variables specific to ScheduleItemQueryProcessor
    using ScheduleItemQueryProcessor::m_userID;
};

TEST_CASE(UNIT_TEST_ID_EVENTQUERY"1")
{
    unit_test_ScheduleItemQueryProcessor unitTestEventLists;

    REQUIRE_EQ(unitTestEventLists.m_userID, static_cast<std::size_t>(1));
    REQUIRE_EQ(unitTestEventLists.m_selfTest, true);
}

TEST_CASE(UNIT_TEST_ID_EVENTQUERY"2 Test all schedule item query exception handling")
{
    unit_test_ScheduleItemQueryProcessor unitTestEventLists;
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlQuery";

    SUBCASE(UNIT_TEST_ID_EVENTQUERY "2.1 ScheduleItemQueryProcessor exception test for get schedule item by schedule item ID")
    {
        ScheduleItemModel_shp testEvent = unitTestEventLists.getScheduleItemById(1);
        REQUIRE(testEvent != nullptr);
        std::string shouldBeEmpty = unitTestEventLists.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestEventLists.m_forceException = true;
        ScheduleItemModel_shp expectNullPtr = unitTestEventLists.getScheduleItemById(1);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestEventLists.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTQUERY"2.2 ScheduleItemQueryProcessor exception test for get all schedule items for a specific date")
    {
        ScheduleItemList testEventList = unitTestEventLists.getUserDaySchedule(common::TestDateValue);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestEventLists.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestEventLists.m_forceException = true;
        ScheduleItemList emptyList = unitTestEventLists.getUserDaySchedule(common::TestDateValue);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestEventLists.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTQUERY"2.3 ScheduleItemQueryProcessor exception test for find all events with a matching title in a date range.")
    {
        std::string titleToMatch("Any scheduleItem title up to 127 characters");
        ScheduleItemList testEventList = unitTestEventLists.findUserScheduleItemsByContentAndDateRange(titleToMatch, common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestEventLists.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestEventLists.m_forceException = true;
        ScheduleItemList emptyList = unitTestEventLists.findUserScheduleItemsByContentAndDateRange(titleToMatch, common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestEventLists.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTQUERY"2.4 ScheduleItemQueryProcessor exception test for find event titles to repeat.")
    {
        std::string titleToMatch("Any scheduleItem title up to 127 characters");
        std::vector<std::string> testTileList = unitTestEventLists.findEventSToRepeat(titleToMatch);
        REQUIRE_FALSE(testTileList.empty());
        std::string shouldBeEmpty = unitTestEventLists.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestEventLists.m_forceException = true;
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlStatement";
        std::vector<std::string> emptyList = unitTestEventLists.findEventSToRepeat(titleToMatch);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestEventLists.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTQUERY"2.5 ScheduleItemQueryProcessor exception test for find all event titles to repeat.")
    {
        std::vector<std::string> testTileList = unitTestEventLists.findEventsForRepeatCompletion();
        REQUIRE_FALSE(testTileList.empty());
        std::string shouldBeEmpty = unitTestEventLists.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestEventLists.m_forceException = true;
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlStatement";
        std::vector<std::string> emptyList = unitTestEventLists.findEventsForRepeatCompletion();
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestEventLists.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_EVENTQUERY "2.5 ScheduleItemQueryProcessor exception test for find all event locations to repeat.")
    {
        std::vector<std::string> testTileList = unitTestEventLists.findLocationsForRepeatCompletion();
        REQUIRE_FALSE(testTileList.empty());
        std::string shouldBeEmpty = unitTestEventLists.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestEventLists.m_forceException = true;
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlStatement";
        std::vector<std::string> emptyList = unitTestEventLists.findLocationsForRepeatCompletion();
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestEventLists.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_
