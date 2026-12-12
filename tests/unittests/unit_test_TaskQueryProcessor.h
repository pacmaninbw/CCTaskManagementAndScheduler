#ifndef UNIT_TEST_TASKQUERYPROCESSOR_H_
#define UNIT_TEST_TASKQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "TaskModel.h"
#include "TaskQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <string>

class unit_test_TaskQueryProcessor : public TaskQueryProcessor
{
public:
    unit_test_TaskQueryProcessor()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using TaskQueryProcessor::m_dbConnection;
    using TaskQueryProcessor::m_errorMessages;
    using TaskQueryProcessor::m_forceError;
    using TaskQueryProcessor::m_forceException;
    using TaskQueryProcessor::m_formatOpts;
    using TaskQueryProcessor::m_listTypeName;
    using TaskQueryProcessor::m_QPmodelName;
    using TaskQueryProcessor::m_selfTest;
    using TaskQueryProcessor::m_showTimeStamps;
    using TaskQueryProcessor::m_stringOnlyResults;
    using TaskQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_TASKQUERY"1 TaskQueryProcessor unit test sanity check.")
{
    unit_test_TaskQueryProcessor unitTestTaskQP;

    REQUIRE_EQ(unitTestTaskQP.getListTypeName(), "TaskQueryProcessor");

    REQUIRE_EQ(unitTestTaskQP.m_selfTest, true);
}

TEST_CASE(UNIT_TEST_ID_TASKQUERY "2 TaskQueryProcessor query exception handling")
{
    unit_test_TaskQueryProcessor unitTestTaskQP;
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlQuery";
    std::size_t testAssignedID = 2;
    std::size_t testTaskID = 56;
    std::size_t testTaskParentID = 50;
    std::string testTaskDescription("Any any task description up to 255 characters");

    SUBCASE(UNIT_TEST_ID_TASKQUERY"2.1 Get a task by task ID")
    {
        TaskModel_shp testTask = unitTestTaskQP.getTaskByTaskID(testTaskID);
        REQUIRE(testTask != nullptr);
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskModel_shp shouldBeNulptr = unitTestTaskQP.getTaskByTaskID(testTaskID);
        REQUIRE(shouldBeNulptr == nullptr);

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKQUERY"2.2 Get all tasks assigned to a users matching a task description")
    {
        TaskList TestTaskList = unitTestTaskQP.getTaskByDescriptionAndAssignedUser(testTaskDescription, testAssignedID);
        REQUIRE_FALSE(TestTaskList.empty());
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskList emptyTaskList = unitTestTaskQP.getTaskByDescriptionAndAssignedUser(testTaskDescription, testAssignedID);
        REQUIRE(emptyTaskList.empty());

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKQUERY"2.3 Get all tasks assigned to a users where task status is NOT Not_Started")
    {
        TaskList TestTaskList = unitTestTaskQP.getActiveTasksForAssignedUser(testAssignedID);
        REQUIRE_FALSE(TestTaskList.empty());
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskList emptyTaskList = unitTestTaskQP.getActiveTasksForAssignedUser(testAssignedID);
        REQUIRE(emptyTaskList.empty());

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKQUERY "2.4 Get all tasks assigned to a users where task status is Not_Started")
    {
        TaskList TestTaskList = unitTestTaskQP.getUnstartedDueForStartForAssignedUser(testAssignedID);
        REQUIRE_FALSE(TestTaskList.empty());
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskList emptyTaskList = unitTestTaskQP.getUnstartedDueForStartForAssignedUser(testAssignedID);
        REQUIRE(emptyTaskList.empty());

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKQUERY "2.5 Get all tasks assigned to a users that were completed after a specific date")
    {
        TaskList TestTaskList = unitTestTaskQP.getTasksCompletedByAssignedAfterDate(testAssignedID, common::TestDateValue);
        REQUIRE_FALSE(TestTaskList.empty());
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskList emptyTaskList = unitTestTaskQP.getTasksCompletedByAssignedAfterDate(testAssignedID, common::TestDateValue);
        REQUIRE(emptyTaskList.empty());

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKQUERY "2.6 Get all tasks assigned to a users that that have a specific parent task ID")
    {
        TaskList TestTaskList = unitTestTaskQP.getTasksByAssignedIDandParentID(testAssignedID, testTaskParentID);
        REQUIRE_FALSE(TestTaskList.empty());
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskList emptyTaskList = unitTestTaskQP.getTasksByAssignedIDandParentID(testAssignedID, testTaskParentID);
        REQUIRE(emptyTaskList.empty());

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_TASKQUERY "2.5 Get the assigned users dashboard task display list")
    {
        TaskList TestTaskList = unitTestTaskQP.getDefaultDashboardTaskList(testAssignedID, common::TestDateValue);
        REQUIRE_FALSE(TestTaskList.empty());
        REQUIRE(unitTestTaskQP.getAllErrorMessages().empty());

        unitTestTaskQP.m_forceException = true;
        TaskList emptyTaskList = unitTestTaskQP.getDefaultDashboardTaskList(testAssignedID, common::TestDateValue);
        REQUIRE(emptyTaskList.empty());

        std::string errorMessage = unitTestTaskQP.getAllErrorMessages();
        REQUIRE_FALSE(errorMessage.empty());
        REQUIRE(errorMessage == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_TASKQUERYPROCESSOR_H_
