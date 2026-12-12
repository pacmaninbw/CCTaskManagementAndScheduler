#ifndef QUERYPROCESSOR_H_
#define QUERYPROCESSOR_H_

// Project Header Files
#include "commonTestValues.h"
#include "ModelDBInterface.h"

// External Libraries
#include <boost/asio.hpp>
#include <boost/mysql.hpp>
#include <boost/mysql/pfr.hpp>

// Standard C++ Header Files
#include <concepts>
#include <exception>
#include <format>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

/*
 * Templated Class to handle model select queries with multiple results.
 */
template<typename ListType, typename DbTransLator>
requires std::is_base_of<ModelDBInterface, ListType>::value
class QueryProcessor : public CoreDBInterface
{
protected:

public:
    QueryProcessor(std::string modelname)
    : CoreDBInterface()
    {
        /*
         * The listTypeName variable is used during testing and debugging.
         */
        m_QPmodelName = modelname;
        std::string tempListType(modelname);
        tempListType.append("QueryProcessor");
        m_listTypeName = tempListType;
    }
    virtual ~QueryProcessor() = default;

    std::string getListTypeName() const noexcept { return m_listTypeName; };
    
    bool runStringOnlyQuery(std::string queryString)
    {
        clearErrorMessages();

        m_stringOnlyResults.clear();
        // Exceptions are handled at a higher level
        boost::mysql::results localResult = runQueryAsync(queryString);
        return processStringOnlyResults(localResult);
    }

protected:
    /*
     * The results of a database query are passed in and converted into a list of
     * model objects.
     */
    virtual std::vector<std::shared_ptr<ListType>>
        processStaticResults(boost::mysql::static_results<boost::mysql::pfr_by_name<DbTransLator>> &queryResults)
    {
        std::vector<std::shared_ptr<ListType>> queryResultValues;
        queryResultValues.clear();
        if (m_selfTest)
        {
            // In self test if we are not forcing errors, the function must return
            // something.
            if (m_forceError)
            {
                return queryResultValues;
            }
            queryResultValues.push_back(std::make_shared<ListType>());
        }
        else {
            if (!queryResults.has_value())
            {
                appendErrorMessage("Query results not valid");
            }
            if (queryResults.warning_count() > 0)
            {
                appendErrorMessage(std::format("Warning count: {}", queryResults.warning_count()));
            }
            for (const DbTransLator& dbTranslator : queryResults.rows())
            {
                queryResultValues.push_back(std::make_shared<ListType>(dbTranslator));
            }
        }

        return queryResultValues;
    }

    /*
     * The query is expecting exactly one model to be returned, such as select
     * by the primarykey.
     */
    virtual std::shared_ptr<ListType> getOneStaticResult(boost::mysql::static_results<boost::mysql::pfr_by_name<DbTransLator>>& localResult)
    {
        std::vector<std::shared_ptr<ListType>> shouldHaveOnlyOne = processStaticResults(localResult);
        std::shared_ptr<ListType> found = nullptr;

        if (shouldHaveOnlyOne.empty())
        {
            appendErrorMessage(std::format("{} not found!", m_QPmodelName));
            return found;
        }

        if (shouldHaveOnlyOne.size() > 1)
        {
            appendErrorMessage(std::format("Too many {}s found to process", m_QPmodelName));
            return found;
        }

        found = shouldHaveOnlyOne[0];

        return found;
    }

    virtual bool processStringOnlyResults(boost::mysql::results& results)
    {
        if (m_selfTest)
        {
            if (m_forceError)
            {
                return false;
            }
            m_stringOnlyResults.push_back("Test String");
            return true;
        }

        if (results.rows().empty())
        {
            return true;
        }

        for (auto row: results.rows())
        {
            boost::mysql::field_view fieldView = row.at(0);
            if (fieldView.kind() == boost::mysql::field_kind::string)
            {
                std::string returnedValue = fieldView.as_string();
                m_stringOnlyResults.push_back(returnedValue);
            }
    
        }

        return true;
    }

    std::string m_listTypeName;
    std::string m_QPmodelName;
    std::vector<std::string> m_stringOnlyResults;
};

#endif // QUERYPROCESSOR_H_


