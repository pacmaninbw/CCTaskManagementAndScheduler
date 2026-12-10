#ifndef UNIT_TEST_GOALQUERYPROCESSOR_H_
#define UNIT_TEST_GOALQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "GoalQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_GoalQueryProcessor : public GoalQueryProcessor
{
public:
    unit_test_GoalQueryProcessor()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using GoalQueryProcessor::m_dbConnection;
    using GoalQueryProcessor::m_errorMessages;
    using GoalQueryProcessor::m_forceError;
    using GoalQueryProcessor::m_forceException;
    using GoalQueryProcessor::m_formatOpts;
    using GoalQueryProcessor::m_listTypeName;
    using GoalQueryProcessor::m_QPmodelName;
    using GoalQueryProcessor::m_selfTest;
    using GoalQueryProcessor::m_showTimeStamps;
    using GoalQueryProcessor::m_stringOnlyResults;
    using GoalQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_GOALQUERY"1")
{
    unit_test_GoalQueryProcessor unitTestGoalQP;

    REQUIRE_EQ(unitTestGoalQP.m_selfTest, true);
}

#endif // UNIT_TEST_GOALQUERYPROCESSOR_H_

