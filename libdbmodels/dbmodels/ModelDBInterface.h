#ifndef MODELDBINTERFACECORE_H_
#define MODELDBINTERFACECORE_H_

// Project Header Files
#include "CoreDBInterface.h"
#include "TestStatus.h"

// External Libraries
#include <boost/asio.hpp>
#include <boost/mysql.hpp>

// Standard C++ Header Files
#include <chrono>
#include <functional>
#include <memory>
#include <optional>
#include <string>
#include <vector>

using AttributeTestFunction = std::function<TestStatus(void)>;

struct ExceptionTestElement
{
    std::function<TestStatus(void)> testExceptionFunction;
    std::string_view functionUnderTest;
};


class ModelDBInterface : public CoreDBInterface
{
public:
    ModelDBInterface(std::string modelNameIn, std::string primaryKeyNameIn);
    virtual ~ModelDBInterface() = default;
    virtual bool save() noexcept;
    virtual bool insert() noexcept;
    virtual bool update() noexcept;
    virtual bool hide(std::size_t userRequestingDelete) noexcept;
    bool isInDataBase() const noexcept;
    bool isModified() const noexcept;
    void clearModified();
    bool hasRequiredValues();
    void reportMissingFields() noexcept;
    std::string getModelName() { return m_modelName; };
    bool isDeleted() const noexcept { return m_deleted; };
    void setPrimaryKey(std::size_t primaryKey);
    std::size_t getPrimaryKey() const noexcept;
    std::size_t getLastModifiedBy() const;
    void setLastModifiedBy(std::size_t userId) noexcept; 
    void setLastModifiedTimeStamp(std::chrono::system_clock::time_point lastModifiedTS);
    std::chrono::system_clock::time_point getLastModifiedValue();
    void setCreatedTimeStamp(std::chrono::system_clock::time_point createdTS);
    std::chrono::system_clock::time_point getCreatedTSValue();

protected:
    std::string commonCoreVariablesOutput() const;
    std::string conditionallyOutputCoreTimeStamps() const;
/*
 * Each model will have 1 or more required fields, the model must specify what those
 * fields are.
 */
    virtual void initRequiredFields() = 0;
/*
 * Each model must provide formating for Delete, Insert, Update and Select by
 * object ID. Additional select statements will be handled by each model as necessary.
 */
    virtual std::string formatInsertStatement() = 0;
    virtual std::string formatUpdateStatement() = 0;
    virtual std::string formatDeleteStatement() = 0;

/*
 * Get the primary key value after a record is inserted in the database.
 */
    std::size_t getPrimaryKeyValue(boost::mysql::results& dbResultSet);
/*
 * Pre database action checks.
 */
    bool preInsertCheck() noexcept;
    bool preUpdateCheck() noexcept;

 /*
  * common protected variables used by all Models.
  */
    std::size_t m_primaryKey;
    std::string m_modelName;
    std::string m_primaryKeyName;
    bool m_modified;
    bool m_deleted;
    std::size_t m_lastModifiedByUser;
    std::optional<std::chrono::system_clock::time_point> m_createdTimeStamp;
    std::optional<std::chrono::system_clock::time_point> m_lastUpdateTimeStamp;
    char m_delimiter;
    struct RequireField
    {
        std::function<bool(void)> errorCondition;
        std::string fieldName;
    };
    std::vector<RequireField> m_missingRequiredFieldsTests;

};

using AnyModel_shp = std::shared_ptr<ModelDBInterface>;

#endif // MODELDBINTERFACECORE_H_


