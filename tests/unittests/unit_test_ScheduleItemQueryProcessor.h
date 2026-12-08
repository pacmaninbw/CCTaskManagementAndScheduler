#ifndef UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_
#define UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_

// Project Header Files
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
    using ScheduleItemQueryProcessor::m_dbConnection;
    using ScheduleItemQueryProcessor::m_errorMessages;
    using ScheduleItemQueryProcessor::m_forceError;
    using ScheduleItemQueryProcessor::m_forceException;
    using ScheduleItemQueryProcessor::m_formatOpts;
    using ScheduleItemQueryProcessor::m_selfTest;
    using ScheduleItemQueryProcessor::m_showTimeStamps;
    using ScheduleItemQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_EVENTQUERY"1")
{

}

#endif // UNIT_TEST_SCHEDULEITEMLQUERYPROCESSOR_H_

