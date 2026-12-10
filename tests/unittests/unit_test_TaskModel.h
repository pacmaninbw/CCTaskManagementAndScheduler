#ifndef UNIT_TEST_TASKMODEL_H_
#define UNIT_TEST_TASKMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "TaskModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_TaskModel : public TaskModel
{
public:
// Member variables from CoreDBInterface or ModelDBInterface
    using TaskModel::m_primaryKey;
    using TaskModel::m_errorMessages;
    using TaskModel::m_dbConnection;
    using TaskModel::m_verboseOutput;
    using TaskModel::m_forceError;
    using TaskModel::m_forceException;
    using TaskModel::m_selfTest;
    using TaskModel::m_showTimeStamps;
    using TaskModel::m_formatOpts;
    using TaskModel::m_lastModifiedByUser;
    using TaskModel::m_createdTimeStamp;
    using TaskModel::m_lastUpdateTimeStamp;
// Members variables from Task Model
    using TaskModel::m_creatorID;
    using TaskModel::m_assignToID;
    using TaskModel::m_description;
    using TaskModel::m_status;
    using TaskModel::m_parentTaskID;
    using TaskModel::m_dueDate;
    using TaskModel::m_planedStart;
    using TaskModel::m_actualStart;
    using TaskModel::m_estimatedCompletion;
    using TaskModel::m_completed;
    using TaskModel::m_estimatedEffort;
    using TaskModel::m_actualEffort;
    using TaskModel::m_priorityCategory;
    using TaskModel::m_priority;
    using TaskModel::m_personal;
};

TEST_CASE("Unit Test TaskModel::setTaskId") {
    unit_test_TaskModel unitTestTask;

    std::size_t testValue = 1;
    unitTestTask.setTaskID(testValue);
    CHECK(unitTestTask.m_primaryKey == testValue);
}

#endif // UNIT_TEST_TASKMODEL_H_

