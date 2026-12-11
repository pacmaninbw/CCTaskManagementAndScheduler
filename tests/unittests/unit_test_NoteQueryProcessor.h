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

TEST_CASE(UNIT_TEST_ID_NOTEQUERY"1 Note Query Processor unit test sanity check.")
{
    unit_test_NoteQueryProcessor unitTestNoteQP;

    REQUIRE_EQ(unitTestNoteQP.getListTypeName(), "NoteModelQueryProcessor");

    REQUIRE_EQ(unitTestNoteQP.m_selfTest, true);
}

TEST_CASE(UNIT_TEST_ID_NOTEQUERY"2 Test all NoteModel query exception handling")
{
    unit_test_NoteQueryProcessor unitTestNoteQP;
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlQuery";

    SUBCASE(UNIT_TEST_ID_NOTEQUERY"2.1 NoteQueryProcessor exception test for get note by note ID")
    {
        NoteModel_shp testNote = unitTestNoteQP.getNoteById(1);
        REQUIRE(testNote != nullptr);
        std::string shouldBeEmpty = unitTestNoteQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestNoteQP.m_forceException = true;
        NoteModel_shp expectNullPtr = unitTestNoteQP.getNoteById(1);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestNoteQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEQUERY"2.2 NoteQueryProcessor exception test for get all notes for a specific user")
    {
        NoteList testEventList = unitTestNoteQP.getAllNotesForUser(1);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestNoteQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestNoteQP.m_forceException = true;
        NoteList emptyList = unitTestNoteQP.getAllNotesForUser(1);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestNoteQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEQUERY"2.3 NoteQueryProcessor exception test for get all notes for a specific user with content similar to search string")
    {
        std::string testSearchString("Any note content up to 1023 characters");

        NoteList testEventList = unitTestNoteQP.getNotesForUserSimlarToContent(1, testSearchString);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestNoteQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestNoteQP.m_forceException = true;
        NoteList emptyList = unitTestNoteQP.getNotesForUserSimlarToContent(1, testSearchString);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestNoteQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEQUERY"2.4 NoteQueryProcessor exception test for get all notes for a specific created in a date range")
    {
        std::string testSearchString("Any note content up to 1023 characters");

        NoteList testEventList = unitTestNoteQP.getAllNotesForUserCreatedInDatgeRange(1, common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestNoteQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestNoteQP.m_forceException = true;
        NoteList emptyList = unitTestNoteQP.getAllNotesForUserCreatedInDatgeRange(1, common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestNoteQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEQUERY "2.4 NoteQueryProcessor exception test for get all notes for a specific edited in a date range")
    {
        std::string testSearchString("Any note content up to 1023 characters");

        NoteList testEventList = unitTestNoteQP.getAllNotesForUserEditedInDatgeRange(1, common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestNoteQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestNoteQP.m_forceException = true;
        NoteList emptyList = unitTestNoteQP.getAllNotesForUserEditedInDatgeRange(1, common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestNoteQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEQUERY "2.4 NoteQueryProcessor exception test for get all notes for a specific date")
    {
        std::string testSearchString("Any note content up to 1023 characters");

        NoteList testEventList = unitTestNoteQP.getDashboardNoteTable(1, common::TestDateValue);
        REQUIRE_FALSE(testEventList.empty());
        std::string shouldBeEmpty = unitTestNoteQP.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestNoteQP.m_forceException = true;
        NoteList emptyList = unitTestNoteQP.getDashboardNoteTable(1, common::TestDateValue);
        REQUIRE(emptyList.empty());
        std::string actualError = unitTestNoteQP.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_NOTEQUERYPROCESSOR_H_

