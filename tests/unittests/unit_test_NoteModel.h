#ifndef UNIT_TEST_NOTEMODEL_H_
#define UNIT_TEST_NOTEMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "NoteModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_NoteModel : public NoteModel
{
public:
    unit_test_NoteModel() { m_selfTest = true; };

    // Member variables from CoreDBInterface or ModelDBInterface
    using NoteModel::m_primaryKey;
    using NoteModel::m_errorMessages;
    using NoteModel::m_dbConnection;
    using NoteModel::m_verboseOutput;
    using NoteModel::m_forceError;
    using NoteModel::m_forceException;
    using NoteModel::m_selfTest;
    using NoteModel::m_showTimeStamps;
    using NoteModel::m_formatOpts;
    using NoteModel::m_lastModifiedByUser;
    using NoteModel::m_createdTimeStamp;
    using NoteModel::m_lastUpdateTimeStamp;
// Member variables from Note Model
    using NoteModel::m_userID;
    using NoteModel::m_content;

};

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"1 Unit Test NoteModel attribute access") {
    unit_test_NoteModel unitTestNote;

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.1 Note ID access")
    {
        std::size_t testValue = 1;
        unitTestNote.setNoteId(testValue);
        REQUIRE_EQ(unitTestNote.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestNote.getNoteId(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestNote.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestNote.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestNote.getCreatedTSValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestNote.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestNote.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestNote.getLastModifiedValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestNote.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestNote.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestNote.getLastModifiedBy(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.5 Get Model Name")
    {
        REQUIRE_EQ(unitTestNote.getModelName(), "Note");
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.6 Note User ID access")
    {
        std::size_t testValue = 23;
        unitTestNote.setUserId(testValue);
        REQUIRE_EQ(unitTestNote.m_userID, testValue);
        REQUIRE_EQ(unitTestNote.getUserId(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"1.6 Note content access")
    {
        std::string testValue("Any note content up to 1023 characters");
        unitTestNote.setContent(testValue);
        REQUIRE_EQ(unitTestNote.m_content, testValue);
        REQUIRE_EQ(unitTestNote.getContent(), testValue);
    }
}

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"2 Test NoteModel Insert")
{
    unit_test_NoteModel unitTestNote;

    unitTestNote.setUserId(23);
    unitTestNote.setContent("Any note content up to 1023 characters");
    unitTestNote.setLastModifiedBy(1);
    unitTestNote.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"2.1 Successful insertion")
    {
        bool insertSucceded = unitTestNote.insert();
        if (!insertSucceded)
        {
            std::cerr << "Note Insert FAILED!!! " << unitTestNote.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (unitTestNote.m_verboseOutput)
    {
        unitTestNote.m_showTimeStamps = true;
        std::cout << unitTestNote << std::endl;
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"2.2 Force Exception")
    {
        unitTestNote.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        unitTestNote.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestNote.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestNote.m_verboseOutput)
        {
            std::cerr << unitTestNote.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(UNIT_TEST_ID_NOTEMODEL"2.3 Missing Require Value")
    {
        unitTestNote.m_forceException = false;
        unitTestNote.m_primaryKey = 0;
        unitTestNote.m_content.clear();
        REQUIRE_FALSE(unitTestNote.insert());
        std::string expectedError = "Note is missing required values!";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestNote.m_verboseOutput)
        {
            std::cerr << unitTestNote.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"2.4 Already in database")
    {
        unitTestNote.m_forceException = false;
        unitTestNote.m_primaryKey = 0;
        unitTestNote.setNoteId(23);
        REQUIRE_FALSE(unitTestNote.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestNote.m_verboseOutput)
        {
            std::cerr << unitTestNote.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"2.5 Not modified")
    {
        unitTestNote.m_forceException = false;
        unitTestNote.m_primaryKey = 0;
        unitTestNote.clearModified();
        REQUIRE_FALSE(unitTestNote.insert());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestNote.m_verboseOutput)
        {
            std::cerr << unitTestNote.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"3 Unit Test NoteModel update")
{
    unit_test_NoteModel unitTestNote;

    unitTestNote.setNoteId(1);
    unitTestNote.setUserId(23);
    unitTestNote.setContent("Any note content up to 1023 characters");
    unitTestNote.setLastModifiedBy(1);
    unitTestNote.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);
    unitTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestNote.update(), true);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"3.2 Force Exception")
    {
        unitTestNote.m_forceException = true;
        REQUIRE_FALSE(unitTestNote.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestNote.m_verboseOutput)
        {
            std::cerr << unitTestNote.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"3.3 Not modified")
    {
        unitTestNote.m_forceException = false;
        unitTestNote.clearModified();
        REQUIRE_FALSE(unitTestNote.update());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestNote.m_verboseOutput)
        {
            std::cerr << unitTestNote.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"4 Unit Test NoteModel delete")
{
    unit_test_NoteModel unitTestNote;

    unitTestNote.setNoteId(1);
    unitTestNote.setUserId(23);
    unitTestNote.setContent("Any note content up to 1023 characters");
    unitTestNote.setLastModifiedBy(1);
    unitTestNote.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestNote.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestNote.hide(1), true);
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"4.2 Force Exception")
    {
        unitTestNote.m_forceException = true;
        REQUIRE_FALSE(unitTestNote.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"4.3 Not in database")
    {
        unitTestNote.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestNote.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"6 Test NoteModel save function")
{
    unit_test_NoteModel unitTestNote;

    unitTestNote.setUserId(23);
    unitTestNote.setContent("Any note content up to 1023 characters");

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"6.1 Missing Require values")
    {
        unitTestNote.m_userID = 0;
        REQUIRE_FALSE(unitTestNote.save());
        std::string expectedError = "Note is missing required values!";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"6.2 Not Modified")
    {
        unitTestNote.clearModified();
        REQUIRE_FALSE(unitTestNote.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(unitTestNote.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"6.3 should insert")
    {
        REQUIRE(unitTestNote.save());
    }

    SUBCASE(UNIT_TEST_ID_NOTEMODEL"6.4 should update")
    {
        unitTestNote.setNoteId(1);
        REQUIRE(unitTestNote.save());
    }
}

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"7 Test Equality Operator")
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

TEST_CASE(UNIT_TEST_ID_NOTEMODEL"9 Test second constructor, the data base side constructor")
{
    NoteDbQueryValues existingDataBaseDat;
    existingDataBaseDat.user_id = 23;
    existingDataBaseDat.id_user_notes = 1;
    existingDataBaseDat.content = "Any note content up to 1023 characters";
    existingDataBaseDat.note_creation = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modifed = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    NoteModel_shp unitTestexistingData = std::make_shared<NoteModel>(existingDataBaseDat);
    REQUIRE(unitTestexistingData != nullptr);
    REQUIRE_EQ(unitTestexistingData->getUserId(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(unitTestexistingData->getNoteId(), static_cast<std::size_t>(existingDataBaseDat.id_user_notes));
    REQUIRE_EQ(unitTestexistingData->getContent(), existingDataBaseDat.content);
    REQUIRE_EQ(unitTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.note_creation));
    REQUIRE_EQ(unitTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
}

#endif // UNIT_TEST_NOTEMODEL_H_
