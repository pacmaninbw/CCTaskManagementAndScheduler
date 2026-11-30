#ifndef UNIT_TEST_NOTEMODEL_H_
#define UNIT_TEST_NOTEMODEL_H_

// Project Header Files
#include "NoteModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_NoteModel : public NoteModel
{
public:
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

TEST_CASE("Unit Test NoteModel::setNoteId") {
    unit_test_NoteModel unitTestNote;

    std::size_t testValue = 1;
    unitTestNote.setNoteId(testValue);
    CHECK(unitTestNote.m_primaryKey == testValue);
}

#endif // UNIT_TEST_NOTEMODEL_H_
