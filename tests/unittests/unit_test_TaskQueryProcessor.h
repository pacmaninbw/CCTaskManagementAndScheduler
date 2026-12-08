#ifndef UNIT_TEST_TASKQUERYPROCESSOR_H_
#define UNIT_TEST_TASKQUERYPROCESSOR_H_

// Project Header Files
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
    using TaskQueryProcessor::m_dbConnection;
    using TaskQueryProcessor::m_errorMessages;
    using TaskQueryProcessor::m_forceError;
    using TaskQueryProcessor::m_forceException;
    using TaskQueryProcessor::m_formatOpts;
    using TaskQueryProcessor::m_selfTest;
    using TaskQueryProcessor::m_showTimeStamps;
    using TaskQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_TASKQUERY"1")
{
    unit_test_TaskQueryProcessor unitTestNote;

//    std::size_t testValue = 1;
//    unitTestNote.setNoteId(testValue);
//    CHECK(unitTestNote.m_primaryKey == testValue);
}

#endif // UNIT_TEST_TASKQUERYPROCESSOR_H_

