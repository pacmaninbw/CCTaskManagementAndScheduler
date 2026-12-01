// Project Header Files
#include "CommandLineParser.h"
#include "commonTestValues.h"
#include "ModelDBInterface.h"

// External Libraries
#include <boost/asio.hpp>
#include <boost/mysql.hpp>

// Standard C++ Header Files
#include <chrono>
#include <exception>
#include <iostream>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

ModelDBInterface::ModelDBInterface(std::string modelNameIn, std::string primaryKeyNameIn)
: CoreDBInterface(), m_primaryKey{0}, m_modified{false}, m_deleted{false}, m_lastModifiedByUser{0}
{
    m_modelName = modelNameIn;
    m_primaryKeyName = primaryKeyNameIn;
    m_delimiter = ';';  
}

bool ModelDBInterface::save() noexcept
{
    if (!isModified())
    {
        appendErrorMessage(std::format("{} not modified, no changes to save", m_modelName));
        return false;
    }

    if (isInDataBase())
    {
        return update();
    }
    else
    {
        return insert();
    }
}

bool ModelDBInterface::insert() noexcept
{
    if (!preInsertCheck())
    {
        return false;
    }

    try
    {
        boost::mysql::results localResult = runQueryAsync(formatInsertStatement());
        m_primaryKey =  getPrimaryKeyValue(localResult);
        clearModified();
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In {}.insert : {}", m_modelName, e.what()));
        return false;
    }

    return true;
}

bool ModelDBInterface::update() noexcept
{
    if (!preUpdateCheck())
    {
        return false;
    }

    try
    {
        boost::mysql::results localResult = runQueryAsync(formatUpdateStatement());
        clearModified();
            
        return true;
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In {}.update : {}", m_modelName, e.what()));
        return false;
    }
}

bool ModelDBInterface::hide([[maybe_unused]]std::size_t userRequestingDelete) noexcept
{
    clearErrorMessages();

    if (!isInDataBase())
    {
        appendErrorMessage(std::format("{} not in Database, nothing to delete!", m_modelName));

        return false;
    }

    try
    {
        boost::mysql::results localResult = runQueryAsync(formatDeleteStatement());

        m_deleted = true;
        
        return true;
    }

    catch(const std::exception& e)
    {
        appendErrorMessage(std::format("In {}.hide() : {}", m_modelName, e.what()));
        return false;
    }
}

bool ModelDBInterface::isInDataBase() const noexcept
{
    return !m_forceError? (m_primaryKey > 0) : false;
}

bool ModelDBInterface::isModified() const noexcept
{
    return m_modified;
}

void ModelDBInterface::clearModified()
{
    if (!(m_selfTest && m_forceError))
    {
        m_modified = false;
    }
}

bool ModelDBInterface::hasRequiredValues()
{
    initRequiredFields();
    for (const auto& fieldTest: m_missingRequiredFieldsTests)
    {
        if (fieldTest.errorCondition())
        {
            return false;
        }
    }
    
    return true;
}

/*
 * Assumes that ModelDBInterface::hasRequiredValues() was called previously and that
 * initRequiredFields() has been called.
 */
void ModelDBInterface::reportMissingFields() noexcept
{
    for (const auto& testAndReport: m_missingRequiredFieldsTests)
    {
        if (testAndReport.errorCondition())
        {
            appendErrorMessage(std::format("Missing {} required {}!", m_modelName, testAndReport.fieldName));
        }
    }
}

void ModelDBInterface::setPrimaryKey(std::size_t primaryKey)
{
    m_modified = true;
    m_primaryKey = primaryKey;
}

std::size_t ModelDBInterface::getPrimaryKey() const noexcept
{
    return m_primaryKey;
}

std::size_t ModelDBInterface::getLastModifiedBy() const
{
    return m_lastModifiedByUser;   
}

void ModelDBInterface::setLastModifiedBy(std::size_t userId) noexcept
{
    m_modified = true;
    m_lastModifiedByUser = userId;
}

void ModelDBInterface::setLastModifiedTimeStamp(std::chrono::system_clock::time_point lastModifiedTS)
{
    m_modified = true;
    m_lastUpdateTimeStamp = lastModifiedTS;
}

std::chrono::system_clock::time_point ModelDBInterface::getLastModifiedValue()
{
    return m_lastUpdateTimeStamp.value();
}

void ModelDBInterface::setCreatedTimeStamp(std::chrono::system_clock::time_point createdTS)
{
    m_modified = true;
    m_createdTimeStamp = createdTS;
}

std::chrono::system_clock::time_point ModelDBInterface::getCreatedTSValue()
{
    return m_createdTimeStamp.value();
}

std::string ModelDBInterface::commonCoreVariablesOutput() const
{
    std::string output;
    constexpr const char* outFmtStr = "\t{}:\t{}\n";

    output.append("Common Core Variables:\n");
    output.append(std::format(outFmtStr, "Model Name", m_modelName));
    output.append(std::format(outFmtStr, "Primary Key", m_primaryKey));
    output.append(std::format(outFmtStr, "Primary Key Name", m_primaryKeyName));
    output.append(std::format(outFmtStr, "Modified", m_modified? "TRUE" : "FALSE"));
    output.append(std::format(outFmtStr, "Deleted", m_deleted? "TRUE" : "FALSE"));
    output.append(std::format(outFmtStr, "Last Modified by User ID", m_lastModifiedByUser));

    output.append(conditionallyOutputCoreTimeStamps());
    output.append("Model Specific Attributes:\n");

    return output;
}

std::string ModelDBInterface::conditionallyOutputCoreTimeStamps() const
{
    std::string output;
    auto showTime = [&](const std::string& label, std::optional<std::chrono::system_clock::time_point> timeStamp)
    {
        output.append(std::format("\t{}: ", label));
        if (timeStamp.has_value())
        {
            output.append(std::format("{}", timeStamp.value()));
        }
        else
        {
            output.append("NO TIMESTAMP VALUE");
        }
        output.append("\n");
    };

    if (m_showTimeStamps || m_forceError)
    {
        showTime("Created", m_createdTimeStamp);
        showTime("Last Updated", m_lastUpdateTimeStamp);
    }

    return output;
}

std::size_t ModelDBInterface::getPrimaryKeyValue(boost::mysql::results &dbResultSet)
{
    // If this is self test then we don't actually connect to the database, the code that
    // tests insert statements still needs a value returned.
    if (m_selfTest)
    {
        return 1;
    }

    std::size_t pKeyValue = dbResultSet.last_insert_id();

    return pKeyValue;
}

bool ModelDBInterface::preInsertCheck() noexcept
{
    clearErrorMessages();

    if (isInDataBase())
    {
        appendErrorMessage(std::format("{} already in Database, use Update!", m_modelName));
        return false;
    }

    if (!isModified())
    {
        appendErrorMessage(std::format("{} not modified!", m_modelName));
        return false;
    }

    if (!hasRequiredValues())
    {
        appendErrorMessage(std::format("{} is missing required values!", m_modelName));
        reportMissingFields();
        return false;
    }

    return true;
}

bool ModelDBInterface::preUpdateCheck() noexcept
{
    clearErrorMessages();

    if (!isInDataBase())
    {
        appendErrorMessage(std::format("{} not in Database, use Insert!", m_modelName));
        return false;
    }

    if (!isModified())
    {
        appendErrorMessage(std::format("{} not modified!", m_modelName));
        return false;
    }

    return true;
}
