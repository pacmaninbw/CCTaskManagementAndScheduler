// Project Header Files
#include "QueryProcessor.h"
#include "chronoBoostConversions.h"
#include "TaskQueryProcessor.h"
#include "TaskModel.h"

// Standard C++ Header Files
#include <chrono>
#include <format>

TaskQueryProcessor::TaskQueryProcessor()
: QueryProcessor<TaskModel, TaskDbQueryValues>("Task")
{
}

static boost::mysql::constant_string_view baseTaskQuery(
    "SELECT tasks.*, task_dependencies.dependent_task FROM tasks LEFT "
    "JOIN task_dependencies ON tasks.task_id = task_dependencies.dependency ");

TaskModel_shp TaskQueryProcessor::getTaskByTaskID(std::size_t taskId) noexcept
{
    clearErrorMessages();
    TaskModel_shp found = nullptr;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.task_id = {}", taskId);

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        found = getOneStaticResult(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, taskId, e.what()));
    }

    return found;
}

TaskList TaskQueryProcessor::getTaskByDescriptionAndAssignedUser(std::string_view description, std::size_t assignedUserID) noexcept
{
    clearErrorMessages();
    TaskList results;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.description = {} ", description);
        boost::mysql::format_sql_to(fctx, "AND tasks.assigned_to = {} ", assignedUserID);
        boost::mysql::format_sql_to(fctx, "AND tasks.deleted <> 1");

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        results = processStaticResults(localResult);
        if (results.empty())
        {
            appendErrorMessage("No Tasks found!");
        }
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, assignedUserID, e.what()));
    }
    
    return results;
}

TaskList TaskQueryProcessor::getActiveTasksForAssignedUser(std::size_t assignedUserID) noexcept
{
    clearErrorMessages();
    TaskList results;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.assigned_to = {} ", assignedUserID);
        boost::mysql::format_sql_to(fctx, "AND tasks.delivered IS NULL ");
        boost::mysql::format_sql_to(fctx, "AND (tasks.task_status IS NOT NULL AND tasks.task_status <> 0) ");
        boost::mysql::format_sql_to(fctx, "AND tasks.deleted <> 1");

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        results = processStaticResults(localResult);
        if (results.empty())
        {
            appendErrorMessage("No Tasks found!");
        }
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, assignedUserID, e.what()));
    }
    
    return results;
}

TaskList TaskQueryProcessor::getUnstartedDueForStartForAssignedUser(std::size_t assignedUserID) noexcept
{
    clearErrorMessages();
    TaskList results;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.assigned_to = {} ", assignedUserID);
        boost::mysql::format_sql_to(fctx, "AND tasks.planned_start < {} ", common::toBoostMySQLDate(common::getTodaysDatePlus(common::OneWeek)));
        boost::mysql::format_sql_to(fctx, "AND (tasks.task_status IS NULL OR tasks.task_status = 0) ");
        boost::mysql::format_sql_to(fctx, "AND tasks.deleted <> 1");

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        results = processStaticResults(localResult);
        if (results.empty())
        {
            appendErrorMessage("No Tasks found!");
        }
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, assignedUserID, e.what()));
    }
    
    return results;
}

TaskList TaskQueryProcessor::getTasksCompletedByAssignedAfterDate(std::size_t assignedUserID,
    std::chrono::year_month_day searchStartDate) noexcept
{
    clearErrorMessages();
    TaskList results;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.assigned_to = {} ", assignedUserID);
        boost::mysql::format_sql_to(fctx, "AND tasks.delivered >= {}", common::toBoostMySQLDate(searchStartDate));

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        results = processStaticResults(localResult);
        if (results.empty())
        {
            appendErrorMessage("No Tasks found!");
        }
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, assignedUserID, e.what()));
    }
    
    return results;
}

TaskList TaskQueryProcessor::getTasksByAssignedIDandParentID(std::size_t assignedUserID, std::size_t parentID) noexcept
{
    clearErrorMessages();
    TaskList results;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.assigned_to = {} ", assignedUserID);
        boost::mysql::format_sql_to(fctx, "AND task_dependencies.dependent_task = {} ", parentID);
        boost::mysql::format_sql_to(fctx, "AND tasks.deleted <> 1");

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        results = processStaticResults(localResult);
        if (results.empty())
        {
            appendErrorMessage("No Tasks found!");
        }
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, assignedUserID, e.what()));
    }
    
    return results;
}

TaskList TaskQueryProcessor::getDefaultDashboardTaskList(std::size_t assignedUserID, std::chrono::year_month_day searchStartDate) noexcept
{
    clearErrorMessages();
    TaskList results;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, baseTaskQuery);
        boost::mysql::format_sql_to(fctx, "WHERE tasks.assigned_to = {} ", assignedUserID);
        boost::mysql::format_sql_to(fctx, "AND tasks.delivered IS NULL ");
        boost::mysql::format_sql_to(fctx, "AND tasks.deleted <> 1 ");
        boost::mysql::format_sql_to(fctx, "AND (tasks.task_status = {} ", static_cast<unsigned int>(TaskModel::TaskStatus::Work_in_Progress));
        boost::mysql::format_sql_to(fctx, "OR tasks.due_date < {}) ", common::toBoostMySQLDate(searchStartDate));
        boost::mysql::format_sql_to(fctx, "ORDER BY tasks.priority_category ASC, tasks.priority ASC");

        StaticQueryTask localResult = staticRunQueryAsync<TaskDbQueryValues>(std::move(fctx).get().value());
        results = processStaticResults(localResult);
        if (results.empty())
        {
            appendErrorMessage("No Tasks found!");
        }

    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In TaskQueryProcessor::{}({}) : {}", __func__, assignedUserID, e.what()));
    }
    
    return results;
}


