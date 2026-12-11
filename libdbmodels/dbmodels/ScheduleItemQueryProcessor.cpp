// Project Header Files
#include "commonUtilities.h"
#include "QueryProcessor.h"
#include "ScheduleItemQueryProcessor.h"
#include "ScheduleItemModel.h"
#include "chronoBoostConversions.h"

// Standard C++ Header Files
#include <chrono>
#include <format>

ScheduleItemQueryProcessor::ScheduleItemQueryProcessor(std::size_t userId)
: QueryProcessor<ScheduleItemModel, ScheduleItemDbQueryValues>("ScheduleItem")
{
    m_userID = userId;
}

ScheduleItemModel_shp ScheduleItemQueryProcessor::getScheduleItemById(std::size_t eventId) noexcept
{
    clearErrorMessages();
    ScheduleItemModel_shp found = nullptr;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_schedule_item ");
        boost::mysql::format_sql_to(fctx, "WHERE user_schedule_item.id_user_schedule_item = {} ", eventId);
        boost::mysql::format_sql_to(fctx, "AND user_schedule_item.deleted <> 1");
        
        StaticQueryEvent localResult = staticRunQueryAsync<ScheduleItemDbQueryValues>(std::move(fctx).get().value());
        found = getOneStaticResult(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In ScheduleItemQueryProcessor::{}({}) : {}", __func__, eventId, e.what()));
    }

    return found;
}

ScheduleItemList ScheduleItemQueryProcessor::getUserDaySchedule(std::chrono::year_month_day scheduleDate) noexcept
{
    clearErrorMessages();

    try
    {
        std::chrono::system_clock::time_point startSearch;
        std::chrono::system_clock::time_point endSearch;
        common::getHourRangeForLocalDate(scheduleDate, startSearch, endSearch);

        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_schedule_item ");
        boost::mysql::format_sql_to(fctx, "WHERE user_schedule_item.user_id = {} ", m_userID);
        boost::mysql::format_sql_to(fctx, "AND user_schedule_item.deleted <> 1 ");
        boost::mysql::format_sql_to(fctx, "AND user_schedule_item.start_date_time >= {} ",
            common::toBoostDateTime(startSearch));
        boost::mysql::format_sql_to(fctx, "AND user_schedule_item.start_date_time <= {} ",
            common::toBoostDateTime(endSearch));
        boost::mysql::format_sql_to(fctx, "ORDER BY user_schedule_item.start_date_time ASC");

        StaticQueryEvent localResult = staticRunQueryAsync<ScheduleItemDbQueryValues>(std::move(fctx).get().value());
        return processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(e.what());
    }
    
    return ScheduleItemList();
}

ScheduleItemList ScheduleItemQueryProcessor::findUserScheduleItemsByContentAndDateRange(
    std::string searchTitle,
    std::chrono::year_month_day searchStart,
    std::chrono::year_month_day searchEnd
) noexcept
{
    clearErrorMessages();

    try
    {
        std::string patternMatcher = wrapSearchContentSQLPatternMatch(searchTitle);
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM user_schedule_item ");
        boost::mysql::format_sql_to(fctx, "WHERE user_id = {} ", m_userID);
        boost::mysql::format_sql_to(fctx, "AND title LIKE {} ", patternMatcher);
        boost::mysql::format_sql_to(fctx, "AND deleted <> 1 ");
        boost::mysql::format_sql_to(fctx, "AND start_date_time >= {} ", common::toBoostMySQLDate(searchStart));
        boost::mysql::format_sql_to(fctx, "AND start_date_time <= {}", common::toBoostMySQLDate(searchEnd));

        StaticQueryEvent localResult = staticRunQueryAsync<ScheduleItemDbQueryValues>(std::move(fctx).get().value());
        return processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(e.what());
    }
    
    return ScheduleItemList();
}

std::vector<std::string> ScheduleItemQueryProcessor::findEventSToRepeat(std::string searchTitle) noexcept
{
    clearErrorMessages();
    std::vector<std::string> matchingEvents;

    try
    {
        std::string contentPattern = wrapSearchContentSQLPatternMatch(searchTitle);

        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT DISTINCT user_schedule_item.title FROM user_schedule_item ");
        boost::mysql::format_sql_to(fctx, "WHERE user_schedule_item.user_id = {} ", m_userID);
        boost::mysql::format_sql_to(fctx, "AND user_schedule_item.title LIKE {} ", contentPattern);

        boost::mysql::format_sql_to(fctx, "ORDER BY user_schedule_item.title ASC");
        boost::mysql::results localResult = runQueryAsync(std::move(fctx).get().value());

        if (!m_selfTest)
        {
            // localresult will abort with an assert in self test
            if (!localResult.rows().empty())
            {
                for (auto row: localResult.rows())
                {
                    matchingEvents.push_back(row.at(0).as_string());    
                }
            }
        }
        else
        {
            if (!m_forceException)
            {
                matchingEvents.push_back("Test String");
            }
        }

        clearErrorMessages();
        return matchingEvents;
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(e.what());
    }
    
    return matchingEvents;
}

std::vector<std::string> ScheduleItemQueryProcessor::findEventsForRepeatCompletion() noexcept
{
    clearErrorMessages();
    std::vector<std::string> matchingEvents;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT DISTINCT user_schedule_item.title FROM user_schedule_item ");
        boost::mysql::format_sql_to(fctx, "WHERE user_schedule_item.user_id = {} ", m_userID);
        boost::mysql::format_sql_to(fctx, "ORDER BY user_schedule_item.title ASC");

        if (runStringOnlyQuery(std::move(fctx).get().value()))
        {
            matchingEvents = m_stringOnlyResults;
        }

        clearErrorMessages();
        return matchingEvents;
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(e.what());
    }
    
    return matchingEvents;
}

std::vector<std::string> ScheduleItemQueryProcessor::findLocationsForRepeatCompletion() noexcept
{
    clearErrorMessages();
    std::vector<std::string> matchingLocations;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT DISTINCT user_schedule_item.location FROM user_schedule_item ");
        boost::mysql::format_sql_to(fctx, "WHERE user_schedule_item.user_id = {} ", m_userID);
        boost::mysql::format_sql_to(fctx, "ORDER BY user_schedule_item.location ASC");

        if (runStringOnlyQuery(std::move(fctx).get().value()))
        {
            matchingLocations = m_stringOnlyResults;
        }

        clearErrorMessages();
        return matchingLocations;
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(e.what());
    }
    
    return matchingLocations;
}


