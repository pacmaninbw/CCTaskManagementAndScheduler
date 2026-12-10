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

#endif // UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_

