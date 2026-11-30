#ifndef UNIT_TEST_SCHEDULEITEMMODEL_H_
#define UNIT_TEST_SCHEDULEITEMMODEL_H_

// Project Header Files
#include "ScheduleItemModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_ScheduleItemModel : public ScheduleItemModel
{
public:
// Member variables from CoreDBInterface or ModelDBInterface
    using ScheduleItemModel::m_primaryKey;
    using ScheduleItemModel::m_errorMessages;
    using ScheduleItemModel::m_dbConnection;
    using ScheduleItemModel::m_verboseOutput;
    using ScheduleItemModel::m_forceError;
    using ScheduleItemModel::m_forceException;
    using ScheduleItemModel::m_selfTest;
    using ScheduleItemModel::m_showTimeStamps;
    using ScheduleItemModel::m_formatOpts;
    using ScheduleItemModel::m_lastModifiedByUser;
    using ScheduleItemModel::m_createdTimeStamp;
    using ScheduleItemModel::m_lastUpdateTimeStamp;
// Members variables from Schedule Item
    using ScheduleItemModel::m_userID;
    using ScheduleItemModel::m_title;
    using ScheduleItemModel::m_startTime;
    using ScheduleItemModel::m_endTime;
    using ScheduleItemModel::m_personal;
    using ScheduleItemModel::m_location;
};

TEST_CASE("Unit Test ScheduleItemModel::setNoteId") {
    unit_test_ScheduleItemModel unitTestScheduleItem;

    std::size_t testValue = 1;
    unitTestScheduleItem.setScheduleItemID(testValue);
    CHECK(unitTestScheduleItem.m_primaryKey == testValue);
}

#endif // UNIT_TEST_SCHEDULEITEMMODEL_H_

