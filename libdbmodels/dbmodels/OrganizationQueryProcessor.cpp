// Project Header Files
#include "chronoBoostConversions.h"
#include "commonUtilities.h"
#include "OrganizationModel.h"
#include "OrganizationQueryProcessor.h"
#include "UserQueryProcessor.h"

// Standard C++ Header Files
#include <chrono>
#include <exception>
#include <format>
#include <string>
#include <vector>


OrganizationQueryProcessor::OrganizationQueryProcessor()
: QueryProcessor<OrganizationModel, OrganizationDbQueryValues>("OrganizationModel")
{

}

OrganizationList OrganizationQueryProcessor::getAllOrganizations() noexcept
{
    clearErrorMessages();

    OrganizationList organizationList;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return organizationList;
}

OrganizationList OrganizationQueryProcessor::getAllActiveOrganizations() noexcept
{
    clearErrorMessages();

    OrganizationList organizationList;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile WHERE organization_profile.deleted <> 1");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return organizationList;
}

OrganizationList OrganizationQueryProcessor::getAllDeletedOrganizations() noexcept
{
    clearErrorMessages();

    OrganizationList organizationList;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile WHERE organization_profile.deleted = 1");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return organizationList;
}

OrganizationList OrganizationQueryProcessor::findOrganizationsByName(std::string orgName) noexcept
{
    clearErrorMessages();
    
    OrganizationList organizationList;

    try
    {
        std::string orgNamePattern = wrapSearchContentSQLPatternMatch(orgName);

        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");
        boost::mysql::format_sql_to(fctx, "WHERE organization_profile.organization_name LIKE {} ", orgNamePattern);
        boost::mysql::format_sql_to(fctx, "AND organization_profile.deleted <> 1");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return organizationList;
}

OrganizationList OrganizationQueryProcessor::findOrganizationsByPrimaryContactID(std::size_t userId) noexcept
{
    clearErrorMessages();
    
    OrganizationList organizationList;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");
        boost::mysql::format_sql_to(fctx, "WHERE organization_profile.primary_contact_user = {} ", userId);
        boost::mysql::format_sql_to(fctx, "AND organization_profile.deleted <> 1");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }
    
    return organizationList;
}

/*
 * This member can only be tested during integration because it depends on the
 * database returning intermediate information used in the query. It also does
 * not generate any SQL code directly, although it calls 2 functions that do.
 * Those 2 functions are unit tested separately.
 */
OrganizationList OrganizationQueryProcessor::findOrganizationsByPrimaryContactName(
    std::string firstName,
    std::string lastName,
    std::string middleInitial
) noexcept
{
    clearErrorMessages();
    
    OrganizationList organizationList;

    UserQueryProcessor userFinder;
    UserModel_shp foundUser = userFinder.getUserByFullName(lastName, firstName, middleInitial);
    if (foundUser == nullptr)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} :", __func__));
        appendErrorMessage(userFinder.getAllErrorMessages());
        return organizationList;
    }

    return findOrganizationsByPrimaryContactID(foundUser->getUserID());
}

OrganizationList OrganizationQueryProcessor::getAllOrganizationsAddedBetween(
    std::chrono::year_month_day startRage,
    std::chrono::year_month_day endRange
) noexcept
{
    clearErrorMessages();
    
    OrganizationList organizationList;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");
        boost::mysql::format_sql_to(fctx, "WHERE organization_profile.created_timestamp >= {} ", common::toBoostMySQLDate(startRage));
        boost::mysql::format_sql_to(fctx, "AND organization_profile.created_timestamp <= {} ", common::toBoostMySQLDate(endRange));
        boost::mysql::format_sql_to(fctx, "AND organization_profile.deleted <> 1");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }
    
    return organizationList;
}

OrganizationList OrganizationQueryProcessor::getAnyOrganizationsAddedOnDate(std::chrono::year_month_day searchDate) noexcept
{
    clearErrorMessages();
    
    OrganizationList organizationList;

    try
    {
        std::chrono::sys_days dateConversion = searchDate;
        std::chrono::system_clock::time_point startSearch = dateConversion;
        std::chrono::system_clock::time_point endSearch = dateConversion + std::chrono::days{1};

        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");
        boost::mysql::format_sql_to(fctx, "WHERE organization_profile.created_timestamp >= {} ", common::toBoostDateTime(startSearch));
        boost::mysql::format_sql_to(fctx, "AND organization_profile.created_timestamp < {} ", common::toBoostDateTime(endSearch));
        boost::mysql::format_sql_to(fctx, "AND organization_profile.deleted <> 1 ");
        boost::mysql::format_sql_to(fctx, "ORDER BY organization_profile.created_timestamp ASC");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return organizationList;
}

OrganizationList OrganizationQueryProcessor::getAnyOrganizationsModifiedOnDate(std::chrono::year_month_day searchDate) noexcept
{
    clearErrorMessages();
    
    OrganizationList organizationList;

    try
    {
        std::chrono::sys_days dateConversion = searchDate;
        std::chrono::system_clock::time_point startSearch = dateConversion;
        std::chrono::system_clock::time_point endSearch = dateConversion + std::chrono::days{1};

        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");
        boost::mysql::format_sql_to(fctx, "WHERE organization_profile.last_modified_time_stamp >= {} ", common::toBoostDateTime(startSearch));
        boost::mysql::format_sql_to(fctx, "AND organization_profile.last_modified_time_stamp < {} ", common::toBoostDateTime(endSearch));
        boost::mysql::format_sql_to(fctx, "AND organization_profile.deleted <> 1 ");
        boost::mysql::format_sql_to(fctx, "ORDER BY organization_profile.last_modified_time_stamp ASC");

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        organizationList = processStaticResults(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return organizationList;
}

OrganizationModel_shp OrganizationQueryProcessor::getOrganizationById(std::size_t id_organization) noexcept
{
    clearErrorMessages();
    
    OrganizationModel_shp found;

    try
    {
        boost::mysql::format_context fctx(getFormatOptions());
        boost::mysql::format_sql_to(fctx, "SELECT * FROM organization_profile ");
        boost::mysql::format_sql_to(fctx, "WHERE organization_profile.id_organization = {} ", id_organization);

        StaticQueryOrganization localResult = staticRunQueryAsync<OrganizationDbQueryValues>(std::move(fctx).get().value());

        found = getOneStaticResult(localResult);
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("OrganizationQueryProcessor::{} : {}", __func__, e.what()));
    }

    return found;
}

