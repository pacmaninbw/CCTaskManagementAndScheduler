#ifndef INTEGRATION_TEST_NOTEMODEL_H_
#define INTEGRATION_TEST_NOTEMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "NoteModel.h"
#include "NoteQueryProcessor.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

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

#endif // INTEGRATION_TEST_NOTEMODEL_H_
