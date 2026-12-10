#ifndef UNIT_TEST_TASKQUERYPROCESSOR_H_
#define UNIT_TEST_TASKQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "TaskQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_TaskQueryProcessor : public TaskQueryProcessor
{
public:
    unit_test_TaskQueryProcessor()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using TaskQueryProcessor::m_dbConnection;
    using TaskQueryProcessor::m_errorMessages;
    using TaskQueryProcessor::m_forceError;
    using TaskQueryProcessor::m_forceException;
    using TaskQueryProcessor::m_formatOpts;
    using TaskQueryProcessor::m_listTypeName;
    using TaskQueryProcessor::m_QPmodelName;
    using TaskQueryProcessor::m_selfTest;
    using TaskQueryProcessor::m_showTimeStamps;
    using TaskQueryProcessor::m_stringOnlyResults;
    using TaskQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_TASKQUERY"1")
{
    unit_test_TaskQueryProcessor unitTestTaskQP;

    REQUIRE_EQ(unitTestTaskQP.m_selfTest, true);
}

#endif // UNIT_TEST_TASKQUERYPROCESSOR_H_

