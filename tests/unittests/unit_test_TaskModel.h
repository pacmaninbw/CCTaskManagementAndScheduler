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
    unit_test_TaskModel()
    {
        m_selfTest = true;
    }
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

TEST_CASE(UNIT_TEST_ID_TASKMODEL"1 Unit Test TaskModel attribute access")
{
    unit_test_TaskModel unitTestTaskModel;

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.1 Task ID access")
    {
        std::size_t testValue = 1;
        unitTestTaskModel.setTaskID(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestTaskModel.getTaskID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestTaskModel.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getCreatedTSValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestTaskModel.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getLastModifiedValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestTaskModel.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestTaskModel.getLastModifiedBy(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.5 Get Model Name")
    {
        REQUIRE_EQ(unitTestTaskModel.getModelName(), "Task");
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.6 Task creating user ID access")
    {
        std::size_t testValue = 23;
        unitTestTaskModel.setCreatorID(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_creatorID, testValue);
        REQUIRE_EQ(unitTestTaskModel.getCreatorID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.7 Task assigned user ID access")
    {
        std::size_t testValue = 24;
        unitTestTaskModel.setAssignToID(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_assignToID, testValue);
        REQUIRE_EQ(unitTestTaskModel.getAssignToID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.8 Task description access")
    {
        std::string testValue("Any any task description up to 255 characters");
        unitTestTaskModel.setDescription(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_description, testValue);
        REQUIRE_EQ(unitTestTaskModel.getDescription(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.9 Task status access")
    {
        TaskModel::TaskStatus testValue = TaskModel::TaskStatus::On_Hold;
        unitTestTaskModel.setStatus(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_status.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getStatus(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.10 Task due date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        unitTestTaskModel.setDueDate(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_dueDate.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getDueDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.11 Task scheduled start date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        unitTestTaskModel.setScheduledStart(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_planedStart.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getScheduledStart(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.12 Task actual start date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        unitTestTaskModel.setactualStartDate(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_actualStart.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getactualStartDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.13 Task expected completion date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        unitTestTaskModel.setEstimatedCompletion(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_estimatedCompletion.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getEstimatedCompletion(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.14 Task completion (delivery) date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        unitTestTaskModel.setCompletionDate(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_completed.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getCompletionDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.15 Task completion (delivery) date access through status change")
    {
        std::chrono::year_month_day testValue = common::getTodaysDate();
        unitTestTaskModel.setStatus(TaskModel::TaskStatus::Complete);
        REQUIRE_EQ(unitTestTaskModel.m_completed.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getCompletionDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.16 Task completion (delivery) date access and status access through status change")
    {
        std::chrono::year_month_day testDateValue = common::getTodaysDate();
        TaskModel::TaskStatus testStatusValue = TaskModel::TaskStatus::Complete;
        unitTestTaskModel.markComplete();
        REQUIRE_EQ(unitTestTaskModel.m_status.value(), testStatusValue);
        REQUIRE_EQ(unitTestTaskModel.getStatus(), testStatusValue);
        REQUIRE_EQ(unitTestTaskModel.m_completed.value(), testDateValue);
        REQUIRE_EQ(unitTestTaskModel.getCompletionDate(), testDateValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.17 Task actual start date access through status change")
    {
        std::chrono::year_month_day testValue = common::getTodaysDate();
        unitTestTaskModel.setStatus(TaskModel::TaskStatus::Work_in_Progress);
        REQUIRE_EQ(unitTestTaskModel.m_actualStart.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getactualStartDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.18.a Task status access using strings")
    {
        std::chrono::year_month_day testValue = common::getTodaysDate();
        TaskModel::TaskStatus testStatusValue = TaskModel::TaskStatus::Work_in_Progress;
        unitTestTaskModel.setStatus("Work in Progress");
        REQUIRE_EQ(unitTestTaskModel.m_status.value(), testStatusValue);
        REQUIRE_EQ(unitTestTaskModel.getStatus(), testStatusValue);
        REQUIRE_EQ(unitTestTaskModel.m_actualStart.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getactualStartDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.18.b Task status access using strings")
    {
        TaskModel::TaskStatus testStatusValue = TaskModel::TaskStatus::Work_in_Progress;
        unitTestTaskModel.setStatus(testStatusValue);
        REQUIRE_EQ(unitTestTaskModel.m_status.value(), testStatusValue);
        REQUIRE_EQ(unitTestTaskModel.getStatusStringVal(), "Work in Progress");
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.19 Task estimated effort access")
    {
        double testValue = 23.5;
        unitTestTaskModel.setEstimatedEffort(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_estimatedEffort, testValue);
        REQUIRE_EQ(unitTestTaskModel.getEstimatedEffort(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "1.20 Task actual effort access")
    {
        double testValue = 23.5;
        unitTestTaskModel.setActualEffortToDate(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_actualEffort, testValue);
        REQUIRE_EQ(unitTestTaskModel.getactualEffortToDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.21 Task add effort access")
    {
        double testValue = 23.5;
        unitTestTaskModel.addEffortHours(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_actualEffort, testValue);
        REQUIRE_EQ(unitTestTaskModel.getactualEffortToDate(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.22.a Task set parent ID access")
    {
        std::size_t testValue = 55;
        unitTestTaskModel.setParentTaskID(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_parentTaskID.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getParentTaskID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.22.b Task set parent ID access")
    {
        std::size_t testValue = 3;
        TaskModel_shp parentTask = std::make_shared<TaskModel>(2, "Any task description up to 255 characters in length");
        parentTask->setTaskID(testValue);
        parentTask->setCreatorID(23);
        parentTask->setAssignToID(24);
        parentTask->setDescription("Any any task description up to 255 characters");
        parentTask->setLastModifiedBy(1);
        parentTask->setEstimatedEffort(23.5);
        parentTask->setScheduledStart(common::TestDateValue);
        parentTask->setDueDate(common::TestDateRangeEndValue);
        parentTask->setPriority(2);
        parentTask->setPriorityGroup(1);

        unitTestTaskModel.setParentTaskID(parentTask);
        REQUIRE_EQ(unitTestTaskModel.m_parentTaskID.value(), testValue);
        REQUIRE_EQ(unitTestTaskModel.getParentTaskID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.22.c Task set parent ID access error")
    {
        unitTestTaskModel.setTaskID(1);
        REQUIRE_THROWS_WITH(unitTestTaskModel.setParentTaskID(1), "Parent Task ID can't be same as current Task id");
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.22.c Task set parent ID access error")
    {
        REQUIRE_THROWS_WITH(unitTestTaskModel.setParentTaskID(0), "Parent Task ID must be greater than zero.");
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.23 Task personal access")
    {
        bool testValue = true;
        unitTestTaskModel.setPersonal(testValue);
        REQUIRE_EQ(unitTestTaskModel.m_personal, testValue);
        REQUIRE_EQ(unitTestTaskModel.isPersonal(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.24.a Task priority access")
    {
        unsigned int testPriorityGroup = 1;
        unsigned int testPriority = 3;
        unitTestTaskModel.setPriorityGroup(testPriorityGroup);
        REQUIRE_EQ(unitTestTaskModel.m_priorityCategory, testPriorityGroup);
        REQUIRE_EQ(unitTestTaskModel.getPriorityGroup(), testPriorityGroup);
        unitTestTaskModel.setPriority(testPriority);
        REQUIRE_EQ(unitTestTaskModel.m_priority, testPriority);
        REQUIRE_EQ(unitTestTaskModel.getPriority(), testPriority);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.24.b Task priority group character access")
    {
        const char testPriorityGroup = 'A';
        unsigned int testPriority = 3;
        unitTestTaskModel.setPriorityGroupC(testPriorityGroup);
        bool priorityIsEqual = unitTestTaskModel.m_priorityCategory == 1;
        REQUIRE(priorityIsEqual);
        priorityIsEqual = unitTestTaskModel.getPriorityGroup() == 1;
        REQUIRE(priorityIsEqual);
        unitTestTaskModel.setPriority(testPriority);
        REQUIRE_EQ(unitTestTaskModel.m_priority, testPriority);
        REQUIRE_EQ(unitTestTaskModel.getPriority(), testPriority);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.24.c Task priority group character access")
    {
        const char testPriorityGroup = 'B';
        unsigned int testPriority = 3;
        unitTestTaskModel.setPriorityGroupC(testPriorityGroup);
        REQUIRE(unitTestTaskModel.m_priorityCategory == 2);
        REQUIRE(unitTestTaskModel.getPriorityGroup() == 2);
        unitTestTaskModel.setPriority(testPriority);
        REQUIRE_EQ(unitTestTaskModel.m_priority, testPriority);
        REQUIRE_EQ(unitTestTaskModel.getPriority(), testPriority);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.25 Task alternate constructor")
    {
        std::size_t testValue = 23;
        TaskModel testCreatorAndAssigned(testValue);
        REQUIRE_EQ(testCreatorAndAssigned.getCreatorID(), testValue);
        REQUIRE_EQ(testCreatorAndAssigned.getAssignToID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"1.26 Task status enum to string conversion")
    {
        std::string testString = unitTestTaskModel.taskStatusString(TaskModel::TaskStatus::Complete);
        REQUIRE_EQ(testString, "Completed");

        testString = unitTestTaskModel.taskStatusString(TaskModel::TaskStatus::Not_Started);
        REQUIRE_EQ(testString, "Not Started");

        testString = unitTestTaskModel.taskStatusString(TaskModel::TaskStatus::On_Hold);
        REQUIRE_EQ(testString, "On Hold");

        testString = unitTestTaskModel.taskStatusString(TaskModel::TaskStatus::Waiting_for_Dependency);
        REQUIRE_EQ(testString, "Waiting for Dependency");

        testString = unitTestTaskModel.taskStatusString(TaskModel::TaskStatus::Work_in_Progress);
        REQUIRE_EQ(testString, "Work in Progress");
    }
}

TEST_CASE(UNIT_TEST_ID_TASKMODEL"2 Test TaskModel Insert")
{
    unit_test_TaskModel unitTestTaskModel;

    unitTestTaskModel.setCreatorID(23);
    unitTestTaskModel.setAssignToID(24);
    unitTestTaskModel.setDescription("Any any task description up to 255 characters");
    unitTestTaskModel.setLastModifiedBy(1);
    unitTestTaskModel.setEstimatedEffort(23.5);
    unitTestTaskModel.setScheduledStart(common::TestDateValue);
    unitTestTaskModel.setDueDate(common::TestDateRangeEndValue);
    unitTestTaskModel.setPriority(2);
    unitTestTaskModel.setPriorityGroup(1);
    unitTestTaskModel.setParentTaskID(3);
    unitTestTaskModel.setStatus(TaskModel::TaskStatus::Work_in_Progress);
    unitTestTaskModel.setEstimatedCompletion(common::TestDateValue);

    SUBCASE(UNIT_TEST_ID_TASKMODEL"2.1 Successful insertion")
    {
        bool insertSucceded = unitTestTaskModel.insert();
        if (!insertSucceded)
        {
            std::cerr << "Task Insert FAILED!!! " << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (unitTestTaskModel.m_verboseOutput)
    {
        unitTestTaskModel.m_showTimeStamps = true;
        std::cout << unitTestTaskModel << std::endl;
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"2.2 Force Exception")
    {
        unitTestTaskModel.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        unitTestTaskModel.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestTaskModel.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestTaskModel.m_verboseOutput)
        {
            std::cerr << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(UNIT_TEST_ID_TASKMODEL"2.3 Missing Require Value")
    {
        unitTestTaskModel.m_forceException = false;
        unitTestTaskModel.m_primaryKey = 0;
        unitTestTaskModel.m_description.clear();
        REQUIRE_FALSE(unitTestTaskModel.insert());
        std::string expectedError = " is missing required values!";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestTaskModel.m_verboseOutput)
        {
            std::cerr << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"2.4 Already in database")
    {
        unitTestTaskModel.m_forceException = false;
        unitTestTaskModel.m_primaryKey = 0;
        unitTestTaskModel.setTaskID(23);
        REQUIRE_FALSE(unitTestTaskModel.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestTaskModel.m_verboseOutput)
        {
            std::cerr << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"2.5 Not modified")
    {
        unitTestTaskModel.m_forceException = false;
        unitTestTaskModel.m_primaryKey = 0;
        unitTestTaskModel.clearModified();
        REQUIRE_FALSE(unitTestTaskModel.insert());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestTaskModel.m_verboseOutput)
        {
            std::cerr << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_TASKMODEL"3 Unit Test TaskModel update")
{
    unit_test_TaskModel unitTestTaskModel;

    unitTestTaskModel.setTaskID(1);
    unitTestTaskModel.setCreatorID(23);
    unitTestTaskModel.setAssignToID(24);
    unitTestTaskModel.setDescription("Any any task description up to 255 characters");
    unitTestTaskModel.setLastModifiedBy(1);
    unitTestTaskModel.setEstimatedEffort(23.5);
    unitTestTaskModel.setScheduledStart(common::TestDateValue);
    unitTestTaskModel.setDueDate(common::TestDateRangeEndValue);
    unitTestTaskModel.setPriority(2);
    unitTestTaskModel.setPriorityGroup(1);
    unitTestTaskModel.setParentTaskID(3);

    SUBCASE(UNIT_TEST_ID_TASKMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestTaskModel.update(), true);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"3.2 Force Exception")
    {
        unitTestTaskModel.m_forceException = true;
        REQUIRE_FALSE(unitTestTaskModel.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestTaskModel.m_verboseOutput)
        {
            std::cerr << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"3.3 Not modified")
    {
        unitTestTaskModel.m_forceException = false;
        unitTestTaskModel.clearModified();
        REQUIRE_FALSE(unitTestTaskModel.update());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestTaskModel.m_verboseOutput)
        {
            std::cerr << unitTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_TASKMODEL"4 Unit Test TaskModel delete")
{
    unit_test_TaskModel unitTestTaskModel;

    unitTestTaskModel.setTaskID(1);
    unitTestTaskModel.setCreatorID(23);
    unitTestTaskModel.setAssignToID(24);
    unitTestTaskModel.setDescription("Any any task description up to 255 characters");
    unitTestTaskModel.setLastModifiedBy(1);
    unitTestTaskModel.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestTaskModel.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_TASKMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestTaskModel.hide(23), true);
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"4.2 Force Exception")
    {
        unitTestTaskModel.m_forceException = true;
        REQUIRE_FALSE(unitTestTaskModel.hide(23));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"4.3 Not in database")
    {
        unitTestTaskModel.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestTaskModel.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL "4.3 Wrong user trying to delete task")
    {
        REQUIRE_FALSE(unitTestTaskModel.hide(24));
        std::string expectedError = "Permission denied, deleting user (";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(UNIT_TEST_ID_TASKMODEL"6 Test TaskModel save function")
{
    unit_test_TaskModel unitTestTaskModel;

    unitTestTaskModel.setCreatorID(23);
    unitTestTaskModel.setAssignToID(24);
    unitTestTaskModel.setDescription("Any any task description up to 255 characters");
    unitTestTaskModel.setLastModifiedBy(1);
    unitTestTaskModel.setEstimatedEffort(23.5);
    unitTestTaskModel.setScheduledStart(common::TestDateValue);
    unitTestTaskModel.setDueDate(common::TestDateRangeEndValue);
    unitTestTaskModel.setPriority(2);
    unitTestTaskModel.setPriorityGroup(1);

    SUBCASE(UNIT_TEST_ID_TASKMODEL"6.1 Missing Require values")
    {
        unitTestTaskModel.m_creatorID = 0;
        REQUIRE_FALSE(unitTestTaskModel.save());
        std::string expectedError = " is missing required values!";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"6.2 Not Modified")
    {
        unitTestTaskModel.clearModified();
        REQUIRE_FALSE(unitTestTaskModel.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(unitTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"6.3 should insert")
    {
        REQUIRE(unitTestTaskModel.save());
    }

    SUBCASE(UNIT_TEST_ID_TASKMODEL"6.4 should update")
    {
        unitTestTaskModel.setTaskID(1);
        REQUIRE(unitTestTaskModel.save());
    }
}

TEST_CASE(UNIT_TEST_ID_TASKMODEL"7 Test Equality Operator")
{
    TaskModel primary;
    TaskModel other;

    primary.setCreatorID(23);
    primary.setTaskID(1);
    primary.setDescription("Any any task description up to 255 characters");
    primary.setCreatedTimeStamp(common::TestTimeStampValue);
    primary.setLastModifiedTimeStamp(common::TestTimeStampValue);

    other = primary;
    bool equality_test = primary == other;
    REQUIRE(equality_test);

    other.setCreatorID(1);
    equality_test = primary == other;
    REQUIRE_FALSE(equality_test);
}

TEST_CASE(UNIT_TEST_ID_TASKMODEL"9 Test second constructor, the data base side constructor")
{
    TaskDbQueryValues existingDataBaseDat;
    existingDataBaseDat.created_by = 23;
    existingDataBaseDat.task_id = 1;
    existingDataBaseDat.description = "Any any task description up to 255 characters";
    existingDataBaseDat.creation_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    TaskModel_shp unitTestexistingData = std::make_shared<TaskModel>(existingDataBaseDat);
    REQUIRE(unitTestexistingData != nullptr);
    REQUIRE_EQ(unitTestexistingData->getCreatorID(), static_cast<std::size_t>(existingDataBaseDat.created_by));
    REQUIRE_EQ(unitTestexistingData->getTaskID(), static_cast<std::size_t>(existingDataBaseDat.task_id));
    REQUIRE_EQ(unitTestexistingData->getDescription(), existingDataBaseDat.description);
    REQUIRE_EQ(unitTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.creation_timestamp));
    REQUIRE_EQ(unitTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
}

#endif // UNIT_TEST_TASKMODEL_H_

