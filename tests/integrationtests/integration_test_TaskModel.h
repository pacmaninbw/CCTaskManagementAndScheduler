#ifndef INTEGRATION_TEST_TASKMODEL_H_
#define INTEGRATION_TEST_TASKMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "TaskModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_TaskModel : public TaskModel
{
public:
    integration_test_TaskModel()
    {
        m_unitTest = true;
    }
    // Member variables from CoreDBInterface or ModelDBInterface
    using TaskModel::m_primaryKey;
    using TaskModel::m_errorMessages;
    using TaskModel::m_dbConnection;
    using TaskModel::m_verboseOutput;
    using TaskModel::m_forceError;
    using TaskModel::m_forceException;
    using TaskModel::m_unitTest;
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

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"1 Unit Test TaskModel attribute access")
{
    integration_test_TaskModel integrationTestTaskModel;

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.1 Task ID access")
    {
        std::size_t testValue = 1;
        integrationTestTaskModel.setTaskID(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_primaryKey, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getTaskID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.2 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestTaskModel.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getCreatedTSValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.3 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestTaskModel.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getLastModifiedValue(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.4 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        integrationTestTaskModel.setLastModifiedBy(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getLastModifiedBy(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.5 Get Model Name")
    {
        REQUIRE_EQ(integrationTestTaskModel.getModelName(), "Task");
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.6 Task creating user ID access")
    {
        std::size_t testValue = 23;
        integrationTestTaskModel.setCreatorID(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_creatorID, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getCreatorID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.7 Task assigned user ID access")
    {
        std::size_t testValue = 24;
        integrationTestTaskModel.setAssignToID(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_assignToID, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getAssignToID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.8 Task description access")
    {
        std::string testValue("Any any task description up to 255 characters");
        integrationTestTaskModel.setDescription(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_description, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getDescription(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.9 Task status access")
    {
        TaskModel::TaskStatus testValue = TaskModel::TaskStatus::On_Hold;
        integrationTestTaskModel.setStatus(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_status.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getStatus(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.10 Task due date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        integrationTestTaskModel.setDueDate(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_dueDate.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getDueDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.11 Task scheduled start date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        integrationTestTaskModel.setScheduledStart(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_planedStart.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getScheduledStart(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.12 Task actual start date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        integrationTestTaskModel.setactualStartDate(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_actualStart.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getactualStartDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.13 Task expected completion date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        integrationTestTaskModel.setEstimatedCompletion(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_estimatedCompletion.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getEstimatedCompletion(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.14 Task completion (delivery) date access")
    {
        std::chrono::year_month_day testValue = common::TestDateValue;
        integrationTestTaskModel.setCompletionDate(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_completed.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getCompletionDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.15 Task completion (delivery) date access through status change")
    {
        std::chrono::year_month_day testValue = common::getTodaysDate();
        integrationTestTaskModel.setStatus(TaskModel::TaskStatus::Complete);
        REQUIRE_EQ(integrationTestTaskModel.m_completed.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getCompletionDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.16 Task completion (delivery) date access and status access through status change")
    {
        std::chrono::year_month_day testDateValue = common::getTodaysDate();
        TaskModel::TaskStatus testStatusValue = TaskModel::TaskStatus::Complete;
        integrationTestTaskModel.markComplete();
        REQUIRE_EQ(integrationTestTaskModel.m_status.value(), testStatusValue);
        REQUIRE_EQ(integrationTestTaskModel.getStatus(), testStatusValue);
        REQUIRE_EQ(integrationTestTaskModel.m_completed.value(), testDateValue);
        REQUIRE_EQ(integrationTestTaskModel.getCompletionDate(), testDateValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.17 Task actual start date access through status change")
    {
        std::chrono::year_month_day testValue = common::getTodaysDate();
        integrationTestTaskModel.setStatus(TaskModel::TaskStatus::Work_in_Progress);
        REQUIRE_EQ(integrationTestTaskModel.m_actualStart.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getactualStartDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.18.a Task status access using strings")
    {
        std::chrono::year_month_day testValue = common::getTodaysDate();
        TaskModel::TaskStatus testStatusValue = TaskModel::TaskStatus::Work_in_Progress;
        integrationTestTaskModel.setStatus("Work in Progress");
        REQUIRE_EQ(integrationTestTaskModel.m_status.value(), testStatusValue);
        REQUIRE_EQ(integrationTestTaskModel.getStatus(), testStatusValue);
        REQUIRE_EQ(integrationTestTaskModel.m_actualStart.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getactualStartDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.18.b Task status access using strings")
    {
        TaskModel::TaskStatus testStatusValue = TaskModel::TaskStatus::Work_in_Progress;
        integrationTestTaskModel.setStatus(testStatusValue);
        REQUIRE_EQ(integrationTestTaskModel.m_status.value(), testStatusValue);
        REQUIRE_EQ(integrationTestTaskModel.getStatusStringVal(), "Work in Progress");
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.19 Task estimated effort access")
    {
        double testValue = 23.5;
        integrationTestTaskModel.setEstimatedEffort(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_estimatedEffort, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getEstimatedEffort(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "1.20 Task actual effort access")
    {
        double testValue = 23.5;
        integrationTestTaskModel.setActualEffortToDate(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_actualEffort, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getactualEffortToDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.21 Task add effort access")
    {
        double testValue = 23.5;
        integrationTestTaskModel.addEffortHours(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_actualEffort, testValue);
        REQUIRE_EQ(integrationTestTaskModel.getactualEffortToDate(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.22.a Task set parent ID access")
    {
        std::size_t testValue = 55;
        integrationTestTaskModel.setParentTaskID(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_parentTaskID.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getParentTaskID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.22.b Task set parent ID access")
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

        integrationTestTaskModel.setParentTaskID(parentTask);
        REQUIRE_EQ(integrationTestTaskModel.m_parentTaskID.value(), testValue);
        REQUIRE_EQ(integrationTestTaskModel.getParentTaskID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.22.c Task set parent ID access error")
    {
        integrationTestTaskModel.setTaskID(1);
        REQUIRE_THROWS_WITH(integrationTestTaskModel.setParentTaskID(1), "Parent Task ID can't be same as current Task id");
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.22.c Task set parent ID access error")
    {
        REQUIRE_THROWS_WITH(integrationTestTaskModel.setParentTaskID(0), "Parent Task ID must be greater than zero.");
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.23 Task personal access")
    {
        bool testValue = true;
        integrationTestTaskModel.setPersonal(testValue);
        REQUIRE_EQ(integrationTestTaskModel.m_personal, testValue);
        REQUIRE_EQ(integrationTestTaskModel.isPersonal(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.24.a Task priority access")
    {
        unsigned int testPriorityGroup = 1;
        unsigned int testPriority = 3;
        integrationTestTaskModel.setPriorityGroup(testPriorityGroup);
        REQUIRE_EQ(integrationTestTaskModel.m_priorityCategory, testPriorityGroup);
        REQUIRE_EQ(integrationTestTaskModel.getPriorityGroup(), testPriorityGroup);
        integrationTestTaskModel.setPriority(testPriority);
        REQUIRE_EQ(integrationTestTaskModel.m_priority, testPriority);
        REQUIRE_EQ(integrationTestTaskModel.getPriority(), testPriority);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.24.b Task priority group character access")
    {
        const char testPriorityGroup = 'A';
        unsigned int testPriority = 3;
        integrationTestTaskModel.setPriorityGroupC(testPriorityGroup);
        bool priorityIsEqual = integrationTestTaskModel.m_priorityCategory == 1;
        REQUIRE(priorityIsEqual);
        priorityIsEqual = integrationTestTaskModel.getPriorityGroup() == 1;
        REQUIRE(priorityIsEqual);
        integrationTestTaskModel.setPriority(testPriority);
        REQUIRE_EQ(integrationTestTaskModel.m_priority, testPriority);
        REQUIRE_EQ(integrationTestTaskModel.getPriority(), testPriority);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.24.c Task priority group character access")
    {
        const char testPriorityGroup = 'B';
        unsigned int testPriority = 3;
        integrationTestTaskModel.setPriorityGroupC(testPriorityGroup);
        REQUIRE(integrationTestTaskModel.m_priorityCategory == 2);
        REQUIRE(integrationTestTaskModel.getPriorityGroup() == 2);
        integrationTestTaskModel.setPriority(testPriority);
        REQUIRE_EQ(integrationTestTaskModel.m_priority, testPriority);
        REQUIRE_EQ(integrationTestTaskModel.getPriority(), testPriority);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.25 Task alternate constructor")
    {
        std::size_t testValue = 23;
        TaskModel testCreatorAndAssigned(testValue);
        REQUIRE_EQ(testCreatorAndAssigned.getCreatorID(), testValue);
        REQUIRE_EQ(testCreatorAndAssigned.getAssignToID(), testValue);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"1.26 Task status enum to string conversion")
    {
        std::string testString = integrationTestTaskModel.taskStatusString(TaskModel::TaskStatus::Complete);
        REQUIRE_EQ(testString, "Completed");

        testString = integrationTestTaskModel.taskStatusString(TaskModel::TaskStatus::Not_Started);
        REQUIRE_EQ(testString, "Not Started");

        testString = integrationTestTaskModel.taskStatusString(TaskModel::TaskStatus::On_Hold);
        REQUIRE_EQ(testString, "On Hold");

        testString = integrationTestTaskModel.taskStatusString(TaskModel::TaskStatus::Waiting_for_Dependency);
        REQUIRE_EQ(testString, "Waiting for Dependency");

        testString = integrationTestTaskModel.taskStatusString(TaskModel::TaskStatus::Work_in_Progress);
        REQUIRE_EQ(testString, "Work in Progress");
    }
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"2 Test TaskModel Insert")
{
    integration_test_TaskModel integrationTestTaskModel;

    integrationTestTaskModel.setCreatorID(23);
    integrationTestTaskModel.setAssignToID(24);
    integrationTestTaskModel.setDescription("Any any task description up to 255 characters");
    integrationTestTaskModel.setLastModifiedBy(1);
    integrationTestTaskModel.setEstimatedEffort(23.5);
    integrationTestTaskModel.setScheduledStart(common::TestDateValue);
    integrationTestTaskModel.setDueDate(common::TestDateRangeEndValue);
    integrationTestTaskModel.setPriority(2);
    integrationTestTaskModel.setPriorityGroup(1);
    integrationTestTaskModel.setParentTaskID(3);
    integrationTestTaskModel.setStatus(TaskModel::TaskStatus::Work_in_Progress);
    integrationTestTaskModel.setEstimatedCompletion(common::TestDateValue);

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"2.1 Successful insertion")
    {
        bool insertSucceded = integrationTestTaskModel.insert();
        if (!insertSucceded)
        {
            std::cerr << "Task Insert FAILED!!! " << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
        REQUIRE(insertSucceded);
    }

    if (integrationTestTaskModel.m_verboseOutput)
    {
        integrationTestTaskModel.m_showTimeStamps = true;
        std::cout << integrationTestTaskModel << std::endl;
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"2.2 Force Exception")
    {
        integrationTestTaskModel.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        integrationTestTaskModel.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestTaskModel.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestTaskModel.m_verboseOutput)
        {
            std::cerr << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"2.3 Missing Require Value")
    {
        integrationTestTaskModel.m_forceException = false;
        integrationTestTaskModel.m_primaryKey = 0;
        integrationTestTaskModel.m_description.clear();
        REQUIRE_FALSE(integrationTestTaskModel.insert());
        std::string expectedError = " is missing required values!";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestTaskModel.m_verboseOutput)
        {
            std::cerr << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"2.4 Already in database")
    {
        integrationTestTaskModel.m_forceException = false;
        integrationTestTaskModel.m_primaryKey = 0;
        integrationTestTaskModel.setTaskID(23);
        REQUIRE_FALSE(integrationTestTaskModel.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestTaskModel.m_verboseOutput)
        {
            std::cerr << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"2.5 Not modified")
    {
        integrationTestTaskModel.m_forceException = false;
        integrationTestTaskModel.m_primaryKey = 0;
        integrationTestTaskModel.clearModified();
        REQUIRE_FALSE(integrationTestTaskModel.insert());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestTaskModel.m_verboseOutput)
        {
            std::cerr << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"3 Unit Test TaskModel update")
{
    integration_test_TaskModel integrationTestTaskModel;

    integrationTestTaskModel.setTaskID(1);
    integrationTestTaskModel.setCreatorID(23);
    integrationTestTaskModel.setAssignToID(24);
    integrationTestTaskModel.setDescription("Any any task description up to 255 characters");
    integrationTestTaskModel.setLastModifiedBy(1);
    integrationTestTaskModel.setEstimatedEffort(23.5);
    integrationTestTaskModel.setScheduledStart(common::TestDateValue);
    integrationTestTaskModel.setDueDate(common::TestDateRangeEndValue);
    integrationTestTaskModel.setPriority(2);
    integrationTestTaskModel.setPriorityGroup(1);
    integrationTestTaskModel.setParentTaskID(3);

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestTaskModel.update(), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"3.2 Force Exception")
    {
        integrationTestTaskModel.m_forceException = true;
        REQUIRE_FALSE(integrationTestTaskModel.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestTaskModel.m_verboseOutput)
        {
            std::cerr << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"3.3 Not modified")
    {
        integrationTestTaskModel.m_forceException = false;
        integrationTestTaskModel.clearModified();
        REQUIRE_FALSE(integrationTestTaskModel.update());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestTaskModel.m_verboseOutput)
        {
            std::cerr << integrationTestTaskModel.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"4 Unit Test TaskModel delete")
{
    integration_test_TaskModel integrationTestTaskModel;

    integrationTestTaskModel.setTaskID(1);
    integrationTestTaskModel.setCreatorID(23);
    integrationTestTaskModel.setAssignToID(24);
    integrationTestTaskModel.setDescription("Any any task description up to 255 characters");
    integrationTestTaskModel.setLastModifiedBy(1);
    integrationTestTaskModel.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestTaskModel.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestTaskModel.hide(23), true);
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"4.2 Force Exception")
    {
        integrationTestTaskModel.m_forceException = true;
        REQUIRE_FALSE(integrationTestTaskModel.hide(23));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"4.3 Not in database")
    {
        integrationTestTaskModel.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestTaskModel.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL "4.3 Wrong user trying to delete task")
    {
        REQUIRE_FALSE(integrationTestTaskModel.hide(24));
        std::string expectedError = "Permission denied, deleting user (";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"6 Test TaskModel save function")
{
    integration_test_TaskModel integrationTestTaskModel;

    integrationTestTaskModel.setCreatorID(23);
    integrationTestTaskModel.setAssignToID(24);
    integrationTestTaskModel.setDescription("Any any task description up to 255 characters");
    integrationTestTaskModel.setLastModifiedBy(1);
    integrationTestTaskModel.setEstimatedEffort(23.5);
    integrationTestTaskModel.setScheduledStart(common::TestDateValue);
    integrationTestTaskModel.setDueDate(common::TestDateRangeEndValue);
    integrationTestTaskModel.setPriority(2);
    integrationTestTaskModel.setPriorityGroup(1);

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"6.1 Missing Require values")
    {
        integrationTestTaskModel.m_creatorID = 0;
        REQUIRE_FALSE(integrationTestTaskModel.save());
        std::string expectedError = " is missing required values!";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"6.2 Not Modified")
    {
        integrationTestTaskModel.clearModified();
        REQUIRE_FALSE(integrationTestTaskModel.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(integrationTestTaskModel.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"6.3 should insert")
    {
        REQUIRE(integrationTestTaskModel.save());
    }

    SUBCASE(INTEGRATION_TEST_ID_TASKMODEL"6.4 should update")
    {
        integrationTestTaskModel.setTaskID(1);
        REQUIRE(integrationTestTaskModel.save());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"7 Test Equality Operator")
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

TEST_CASE(INTEGRATION_TEST_ID_TASKMODEL"9 Test second constructor, the data base side constructor")
{
    TaskDbQueryValues existingDataBaseDat;
    existingDataBaseDat.created_by = 23;
    existingDataBaseDat.task_id = 1;
    existingDataBaseDat.description = "Any any task description up to 255 characters";
    existingDataBaseDat.creation_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    TaskModel_shp integrationTestexistingData = std::make_shared<TaskModel>(existingDataBaseDat);
    REQUIRE(integrationTestexistingData != nullptr);
    REQUIRE_EQ(integrationTestexistingData->getCreatorID(), static_cast<std::size_t>(existingDataBaseDat.created_by));
    REQUIRE_EQ(integrationTestexistingData->getTaskID(), static_cast<std::size_t>(existingDataBaseDat.task_id));
    REQUIRE_EQ(integrationTestexistingData->getDescription(), existingDataBaseDat.description);
    REQUIRE_EQ(integrationTestexistingData->getCreatedTSValue(), common::toChronoTimePoint(existingDataBaseDat.creation_timestamp));
    REQUIRE_EQ(integrationTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
}

#endif // INTEGRATION_TEST_TASKMODEL_H_

