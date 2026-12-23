#ifndef INTEGRATION_TEST_NOTEMODEL_H_
#define INTEGRATION_TEST_NOTEMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "commonUtilities.h"
#include "NoteModel.h"
#include "NoteQueryProcessor.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <format>
#include <memory>
#include <vector>

class integration_test_NoteModel : public NoteModel
{
public:
    // Member variables from CoreDBInterface or ModelDBInterface
    using NoteModel::m_dbConnection;
    using NoteModel::m_unitTest;
};

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"1 Integration test NoteModel sanity check") {
    integration_test_NoteModel integrationTestNote;

    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    REQUIRE_FALSE(integrationTestNote.m_unitTest);
    REQUIRE(integrationTestNote.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestNote.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestNote.m_dbConnection.database == "test_ptsdb");
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"2 Test NoteModel Insert")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "2.1 Test NoteModel insert failure not modified")
    {
        NoteModel noteInsertFail;
        REQUIRE_FALSE(noteInsertFail.insert());
        REQUIRE(noteInsertFail.getAllErrorMessages() == doctest::Contains(" not modified!"));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "2.2 Test NoteModel insert failure already in database")
    {
        NoteModel noteInsertFail;
        noteInsertFail.setNoteId(1);
        REQUIRE_FALSE(noteInsertFail.insert());
        REQUIRE(noteInsertFail.getAllErrorMessages() == doctest::Contains(" already in Database, use Update!"));
        noteInsertFail.setNoteId(0); // reset for additional testing
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "2.3 Test NoteModel insert missing required fields")
    {
        NoteModel noteInsertTest;
        REQUIRE_FALSE(noteInsertTest.insert());
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains(" not modified!"));

        noteInsertTest.setUserId(0);    // set modified to true
        REQUIRE_FALSE(noteInsertTest.insert());
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("Content"));

        noteInsertTest.setUserId(userOne->getUserID());
        REQUIRE_FALSE(noteInsertTest.insert());
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE_FALSE(noteInsertTest.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("Content"));

        noteInsertTest.setContent("This is a integration test of the NoteModel");
        noteInsertTest.setUserId(0);
        REQUIRE_FALSE(noteInsertTest.insert());
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("is missing required values!"));
        REQUIRE(noteInsertTest.getAllErrorMessages() == doctest::Contains("User ID"));
        REQUIRE_FALSE(noteInsertTest.getAllErrorMessages() == doctest::Contains("Content"));

        noteInsertTest.setUserId(userOne->getUserID());
        REQUIRE(noteInsertTest.insert());
        REQUIRE(noteInsertTest.getAllErrorMessages().empty());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"3 Integration test NoteModel update")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "3.1 Integration test NoteModel update failure path")
    {
        NoteModel noteUpdateTest;
        REQUIRE_FALSE(noteUpdateTest.update());
        REQUIRE(noteUpdateTest.getAllErrorMessages() == doctest::Contains(" not in Database, use Insert!"));

        noteUpdateTest.setNoteId(1);
        noteUpdateTest.clearModified();
        REQUIRE_FALSE(noteUpdateTest.update());
        std::cerr << noteUpdateTest << std::endl;
        REQUIRE(noteUpdateTest.getAllErrorMessages() == doctest::Contains(" not modified!"));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "3.2 Integration test NoteModel update real update")
    {
        NoteQueryProcessor testNoteQueries;
        NoteList userOneNotes = testNoteQueries.getAllNotesForUser(userOne->getUserID());
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(userOneNotes.empty());
        NoteModel_shp editedNote = userOneNotes[0];
        editedNote->setContent("This notes content has been edited");
        REQUIRE(editedNote->update());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"4 Integration test NoteModel delete")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    NoteQueryProcessor testNoteQueries;
    NoteList userOneNotes = testNoteQueries.getAllNotesForUser(userOne->getUserID());
    REQUIRE(testNoteQueries.getAllErrorMessages().empty());
    REQUIRE_FALSE(userOneNotes.empty());

    NoteModel_shp noteToDelete = userOneNotes[0];
    REQUIRE(noteToDelete->hide(userOne->getUserID()));

    NoteList noNotesNow = testNoteQueries.getAllNotesForUser(userOne->getUserID());
    REQUIRE(testNoteQueries.getAllErrorMessages().empty());
    REQUIRE(noNotesNow.empty());
}

static NoteList noteTestControlList;
TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL "5 Integration test NoteModel all queries")
{
    NoteQueryProcessor testNoteQueries;
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");
    REQUIRE(userOne != nullptr);

    // Warning, each subcase reruns this code, prevent filling the control test list multiple times
    std::size_t loopMax = 10;
    if (noteTestControlList.empty())
    {
        for (std::size_t i = 0; i < loopMax; ++i)
        {
            NoteModel_shp testNoteQueryData = std::make_shared<NoteModel>();
            testNoteQueryData->setUserId(userOne->getUserID());
            testNoteQueryData->setCreatedTimeStamp(common::TestTimeStampValue);
            testNoteQueryData->setContent(std::format("Test note {} of {} notes for user {} {} {}", i + 1,
                loopMax, userOne->getFirstName(), userOne->getMiddleInitial(), userOne->getLastName()));
            REQUIRE(testNoteQueryData->insert());
            noteTestControlList.push_back(std::move(testNoteQueryData));
        }
    }
    REQUIRE_FALSE(noteTestControlList.empty());
    REQUIRE_EQ(noteTestControlList.size(), loopMax);

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"5.1 Integration test NoteModel query get Note by Note ID")
    {
        NoteModel_shp imFound = testNoteQueries.getNoteById(noteTestControlList[4]->getNoteId());
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE(imFound != nullptr);
        REQUIRE(imFound->getContent() == doctest::Contains("Test note 5"));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "5.2 Integration test NoteModel query get all of a users notes")
    {
        NoteList allUserOneNotes = testNoteQueries.getAllNotesForUser(userOne->getUserID());
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(allUserOneNotes.empty());
        REQUIRE_EQ(allUserOneNotes.size(), noteTestControlList.size());
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL "5.3 Integration test NoteModel query get Notes by user ID and similar content")
    {
        std::string searchString(std::format(" of {} notes for user {} {} {}", loopMax,
            userOne->getFirstName(), userOne->getMiddleInitial(), userOne->getLastName()));
        NoteList similarNotes = testNoteQueries.getNotesForUserSimlarToContent(userOne->getUserID(), searchString);
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(similarNotes.empty());
        REQUIRE_EQ(similarNotes.size(), noteTestControlList.size());

        // Test something more specific
        searchString = "Test note 5";
        NoteList shouldOnlyBeOne = testNoteQueries.getNotesForUserSimlarToContent(userOne->getUserID(), searchString);
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(shouldOnlyBeOne.empty());
        REQUIRE_EQ(shouldOnlyBeOne.size(), static_cast<std::size_t>(1));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"5.4 Integration test NoteModel query get Notes by user ID created in a range of dates")
    {
        NoteList allUserOneNotesInRange = testNoteQueries.getAllNotesForUserCreatedInDatgeRange(userOne->getUserID(),
            common::TestDateRangeStartValue, common::TestDateRangeEndValue);
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(allUserOneNotesInRange.empty());
        REQUIRE_GE(allUserOneNotesInRange.size(), static_cast<std::size_t>(1));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"5.5 Integration test NoteModel query get Notes by user ID modified in a range of dates")
    {
        NoteList allUserOneNotesInRange = testNoteQueries.getAllNotesForUserEditedInDatgeRange(userOne->getUserID(),
            common::getTodaysDateMinus(2), common::getTodaysDatePlus(2));
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(allUserOneNotesInRange.empty());
        REQUIRE_GE(allUserOneNotesInRange.size(), static_cast<std::size_t>(1));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"5.6 Integration test NoteModel query get Notes by user ID modified in a range of dates")
    {
        NoteList userOneDashboardView = testNoteQueries.getDashboardNoteTable(userOne->getUserID(), common::TestDateValue);
        REQUIRE(testNoteQueries.getAllErrorMessages().empty());
        REQUIRE_FALSE(userOneDashboardView.empty());
        REQUIRE_EQ(userOneDashboardView.size(), noteTestControlList.size());
    }
}

#endif // INTEGRATION_TEST_NOTEMODEL_H_
