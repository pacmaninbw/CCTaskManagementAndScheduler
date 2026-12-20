#ifndef INTEGRATION_TEST_NOTEMODEL_H_
#define INTEGRATION_TEST_NOTEMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "NoteModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_NoteModel : public NoteModel
{
public:
    integration_test_NoteModel() { m_unitTest = true; };

    // Member variables from CoreDBInterface or ModelDBInterface
    using NoteModel::m_primaryKey;
    using NoteModel::m_errorMessages;
    using NoteModel::m_dbConnection;
    using NoteModel::m_verboseOutput;
    using NoteModel::m_forceError;
    using NoteModel::m_forceException;
    using NoteModel::m_unitTest;
    using NoteModel::m_showTimeStamps;
    using NoteModel::m_formatOpts;
    using NoteModel::m_lastModifiedByUser;
    using NoteModel::m_createdTimeStamp;
    using NoteModel::m_lastUpdateTimeStamp;
// Member variables from Note Model
    using NoteModel::m_userID;
    using NoteModel::m_content;

};

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"1 Unit Test NoteModel attribute access") {
    integration_test_NoteModel integrationTestNote;

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.1 Note ID access")
    {
        std::size_t testValue = 1;
        integrationTestNote.setNoteId(testValue);
        REQUIRE_EQ(integrationTestNote.m_primaryKey, testValue);
        REQUIRE_EQ(integrationTestNote.getNoteId(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestNote.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestNote.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestNote.getCreatedTSValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestNote.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestNote.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestNote.getLastModifiedValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        integrationTestNote.setLastModifiedBy(testValue);
        REQUIRE_EQ(integrationTestNote.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(integrationTestNote.getLastModifiedBy(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.5 Get Model Name")
    {
        REQUIRE_EQ(integrationTestNote.getModelName(), "Note");
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.6 Note User ID access")
    {
        std::size_t testValue = 23;
        integrationTestNote.setUserId(testValue);
        REQUIRE_EQ(integrationTestNote.m_userID, testValue);
        REQUIRE_EQ(integrationTestNote.getUserId(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"1.6 Note content access")
    {
        std::string testValue("Any note content up to 1023 characters");
        integrationTestNote.setContent(testValue);
        REQUIRE_EQ(integrationTestNote.m_content, testValue);
        REQUIRE_EQ(integrationTestNote.getContent(), testValue);
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"2 Test NoteModel Insert")
{
    integration_test_NoteModel integrationTestNote;

    integrationTestNote.setUserId(23);
    integrationTestNote.setContent("Any note content up to 1023 characters");
    integrationTestNote.setLastModifiedBy(1);
    integrationTestNote.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"2.1 Successful insertion")
    {
        bool insertSucceded = integrationTestNote.insert();
        if (!insertSucceded)
        {
            std::cerr << "Note Insert FAILED!!! " << integrationTestNote.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (integrationTestNote.m_verboseOutput)
    {
        integrationTestNote.m_showTimeStamps = true;
        std::cout << integrationTestNote << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"2.2 Force Exception")
    {
        integrationTestNote.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        integrationTestNote.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestNote.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestNote.m_verboseOutput)
        {
            std::cerr << integrationTestNote.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"2.3 Missing Require Value")
    {
        integrationTestNote.m_forceException = false;
        integrationTestNote.m_primaryKey = 0;
        integrationTestNote.m_content.clear();
        REQUIRE_FALSE(integrationTestNote.insert());
        std::string expectedError = "Note is missing required values!";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestNote.m_verboseOutput)
        {
            std::cerr << integrationTestNote.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"2.4 Already in database")
    {
        integrationTestNote.m_forceException = false;
        integrationTestNote.m_primaryKey = 0;
        integrationTestNote.setNoteId(23);
        REQUIRE_FALSE(integrationTestNote.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestNote.m_verboseOutput)
        {
            std::cerr << integrationTestNote.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"2.5 Not modified")
    {
        integrationTestNote.m_forceException = false;
        integrationTestNote.m_primaryKey = 0;
        integrationTestNote.clearModified();
        REQUIRE_FALSE(integrationTestNote.insert());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestNote.m_verboseOutput)
        {
            std::cerr << integrationTestNote.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"3 Unit Test NoteModel update")
{
    integration_test_NoteModel integrationTestNote;

    integrationTestNote.setNoteId(1);
    integrationTestNote.setUserId(23);
    integrationTestNote.setContent("Any note content up to 1023 characters");
    integrationTestNote.setLastModifiedBy(1);
    integrationTestNote.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);
    integrationTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestNote.update(), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"3.2 Force Exception")
    {
        integrationTestNote.m_forceException = true;
        REQUIRE_FALSE(integrationTestNote.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestNote.m_verboseOutput)
        {
            std::cerr << integrationTestNote.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"3.3 Not modified")
    {
        integrationTestNote.m_forceException = false;
        integrationTestNote.clearModified();
        REQUIRE_FALSE(integrationTestNote.update());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestNote.m_verboseOutput)
        {
            std::cerr << integrationTestNote.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"4 Unit Test NoteModel delete")
{
    integration_test_NoteModel integrationTestNote;

    integrationTestNote.setNoteId(1);
    integrationTestNote.setUserId(23);
    integrationTestNote.setContent("Any note content up to 1023 characters");
    integrationTestNote.setLastModifiedBy(1);
    integrationTestNote.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestNote.hide(1), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"4.2 Force Exception")
    {
        integrationTestNote.m_forceException = true;
        REQUIRE_FALSE(integrationTestNote.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"4.3 Not in database")
    {
        integrationTestNote.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestNote.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"6 Test NoteModel save function")
{
    integration_test_NoteModel integrationTestNote;

    integrationTestNote.setUserId(23);
    integrationTestNote.setContent("Any note content up to 1023 characters");

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"6.1 Missing Require values")
    {
        integrationTestNote.m_userID = 0;
        REQUIRE_FALSE(integrationTestNote.save());
        std::string expectedError = "Note is missing required values!";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"6.2 Not Modified")
    {
        integrationTestNote.clearModified();
        REQUIRE_FALSE(integrationTestNote.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(integrationTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"6.3 should insert")
    {
        REQUIRE(integrationTestNote.save());
    }

    SUBCASE(INTEGRATION_TEST_ID_NOTEMODEL"6.4 should update")
    {
        integrationTestNote.setNoteId(1);
        REQUIRE(integrationTestNote.save());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"7 Test Equality Operator")
{
    NoteModel primary;
    NoteModel other;

    primary.setUserId(23);
    primary.setNoteId(1);
    primary.setContent("Any note content up to 1023 characters");
    primary.setCreatedTimeStamp(common::TestTimeStampValue);
    primary.setLastModifiedTimeStamp(common::TestTimeStampValue);

    other = primary;
    bool equality_test = primary == other;
    REQUIRE(equality_test);

    other.setUserId(1);
    equality_test = primary == other;
    REQUIRE_FALSE(equality_test);
}

TEST_CASE(INTEGRATION_TEST_ID_NOTEMODEL"9 Test second constructor, the data base side constructor")
{
    NoteDbQueryValues existingDataBaseDat;
    existingDataBaseDat.user_id = 23;
    existingDataBaseDat.id_user_notes = 1;
    existingDataBaseDat.content = "Any note content up to 1023 characters";
    existingDataBaseDat.note_creation = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modifed = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    NoteModel_shp integrationTestexistingData = std::make_shared<NoteModel>(existingDataBaseDat);
    REQUIRE(integrationTestexistingData != nullptr);
    REQUIRE_EQ(integrationTestexistingData->getUserId(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(integrationTestexistingData->getNoteId(), static_cast<std::size_t>(existingDataBaseDat.id_user_notes));
    REQUIRE_EQ(integrationTestexistingData->getContent(), existingDataBaseDat.content);
    REQUIRE_EQ(integrationTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.note_creation));
    REQUIRE_EQ(integrationTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
}

#endif // INTEGRATION_TEST_NOTEMODEL_H_
