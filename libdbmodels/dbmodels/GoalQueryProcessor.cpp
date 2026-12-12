// Project Header Files
#include "QueryProcessor.h"
#include "GoalQueryProcessor.h"
#include "UserGoalModel.h"

// Standard C++ Header Files
#include <format>

GoalQueryProcessor::GoalQueryProcessor()
: QueryProcessor<UserGoalModel, GoalDbQueryValues>("UserGoalModel")
{
}

UserGoalModel_shp GoalQueryProcessor::getGoalById(std::size_t goalId) noexcept
{
    clearErrorMessages();
    UserGoalModel_shp found = nullptr;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_goals WHERE user_goals.id_user_goals = {}", goalId);
        StaticQueryGoal staticResults = staticRunQueryAsync<GoalDbQueryValues>(std::move(fctx).get().value());
        found = getOneStaticResult(staticResults);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In GoalQueryProcessor::{}({}) : {}", __func__, goalId, e.what()));
    }

    return found;
}

UserGoalModel_shp GoalQueryProcessor::findGoalByUserIdAndExactDescription(std::size_t userId, std::string fullDescription) noexcept
{
    clearErrorMessages();
    UserGoalModel_shp found = nullptr;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_goals ");
        boost::mysql::format_sql_to(fctx, "WHERE user_goals.user_id = {} ", userId);
        boost::mysql::format_sql_to(fctx, "AND user_goals.description = {} ", fullDescription);
        boost::mysql::format_sql_to(fctx, "AND user_goals.deleted <> 1");

        StaticQueryGoal staticResults = staticRunQueryAsync<GoalDbQueryValues>(std::move(fctx).get().value());
        found = getOneStaticResult(staticResults);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In GoalQueryProcessor::{}({}, {}) : {}", __func__, userId, fullDescription, e.what()));
    }

    return found;
}

UserGoalList GoalQueryProcessor::getAllGoalsForUser(std::size_t userID) noexcept
{
    clearErrorMessages();

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_goals WHERE user_goals.user_id = {} ", userID);
        boost::mysql::format_sql_to(fctx, "AND user_goals.deleted <> 1");

        StaticQueryGoal staticResults = staticRunQueryAsync<GoalDbQueryValues>(std::move(fctx).get().value());
        return processStaticResults(staticResults);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In GoalQueryProcessor::{} : {}", __func__, e.what()));
    }
    
    return UserGoalList();
}

UserGoalList GoalQueryProcessor::getAllChildrenFromParent(UserGoalModel parentGoal) noexcept
{
    clearErrorMessages();

    try
    {
        StaticQueryGoal staticResults = staticRunQueryAsync<GoalDbQueryValues>(formatSelectAllChildGoalsWithParent(parentGoal));
        return processStaticResults(staticResults);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In GoalQueryProcessor::{} : {}", __func__, e.what()));
    }
    
    return UserGoalList();
}

UserGoalList GoalQueryProcessor::findGoalsByUserIdAndSimilarDescription(std::size_t userID, std::string searchString) noexcept
{
    clearErrorMessages();

    try
    {
        std::string searchPattern = wrapSearchContentSQLPatternMatch(searchString);

        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_goals ");
        boost::mysql::format_sql_to(fctx, "WHERE user_goals.user_id = {} ", userID);
        boost::mysql::format_sql_to(fctx, "AND user_goals.description LIKE {} ", searchPattern);
        boost::mysql::format_sql_to(fctx, "AND user_goals.deleted <> 1");

        StaticQueryGoal staticResults = staticRunQueryAsync<GoalDbQueryValues>(std::move(fctx).get().value());
        return processStaticResults(staticResults);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In GoalQueryProcessor::{} : {}", __func__, e.what()));
    }
    
    return UserGoalList();
}

std::string GoalQueryProcessor::formatSelectAllChildGoalsWithParentFromUser(std::size_t parentId, std::size_t userId)
{
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_goals ");
        boost::mysql::format_sql_to(fctx, "WHERE user_goals.user_id = {} ", userId);
        boost::mysql::format_sql_to(fctx, "AND user_goals.parent_goal = {} ", parentId);
        boost::mysql::format_sql_to(fctx, "AND user_goals.deleted <> 1");

        return std::move(fctx).get().value();
}

std::string GoalQueryProcessor::formatSelectAllChildGoalsWithParent(UserGoalModel &parentGoal)
{
    return formatSelectAllChildGoalsWithParentFromUser(parentGoal.getGoalId(), parentGoal.getUserId());
}


