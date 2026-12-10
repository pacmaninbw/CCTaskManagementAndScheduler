#ifndef UNIT_TEST_NOTEQUERYPROCESSOR_H_
#define UNIT_TEST_NOTEQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "NoteQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_NoteQueryProcessor : public NoteQueryProcessor
{
public:
    unit_test_NoteQueryProcessor()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using NoteQueryProcessor::m_dbConnection;
    using NoteQueryProcessor::m_errorMessages;
    using NoteQueryProcessor::m_forceError;
    using NoteQueryProcessor::m_forceException;
    using NoteQueryProcessor::m_formatOpts;
    using NoteQueryProcessor::m_listTypeName;
    using NoteQueryProcessor::m_QPmodelName;
    using NoteQueryProcessor::m_selfTest;
    using NoteQueryProcessor::m_showTimeStamps;
    using NoteQueryProcessor::m_stringOnlyResults;
    using NoteQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_NOTEQUERY"1 ")
{
    unit_test_NoteQueryProcessor unitTestNoteQP;

    REQUIRE_EQ(unitTestNoteQP.m_selfTest, true);
}

#endif // UNIT_TEST_NOTEQUERYPROCESSOR_H_

