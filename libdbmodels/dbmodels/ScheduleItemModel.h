#ifndef SCHEDULEITEMMODEL_H_
#define SCHEDULEITEMMODEL_H_

// Project Header Files
#include "ModelDBInterface.h"

// Standard C++ Header Files
#include <chrono>
#include <format>
#include <iostream>
#include <memory>
#include <optional>
#include <string>

/*
 * Used to retrieve values from the database by the boost library. The names
 * of the variables in the struct must match the names of the columns in
 * the user goal table in the database because the boost reflection library is 
 * used to retrieve them.
 */
struct ScheduleItemDbQueryValues
{
    std::uint64_t id_user_schedule_item;
    std::uint64_t user_id;
    boost::mysql::datetime start_date_time;
    boost::mysql::datetime end_date_time;
    std::string title;
    std::int64_t personal;
    std::optional<std::string> location;
    boost::mysql::datetime created_timestamp;
    boost::mysql::datetime last_modified_time_stamp;
    std::int64_t deleted;
    std::uint64_t last_modified_by_user;
};

class ScheduleItemModel : public ModelDBInterface
{
public:
    ScheduleItemModel();
    ScheduleItemModel(const ScheduleItemDbQueryValues& databaseValues);
    virtual ~ScheduleItemModel() = default;

    std::size_t getScheduleItemID() const { return getPrimaryKey(); };
    std::size_t getUserID() const { return m_userID; };
    std::string getTitle() const { return m_title; };
    std::chrono::system_clock::time_point getStartTime() const { return m_startTime.value(); };
    std::chrono::system_clock::time_point getEndTime() const { return m_endTime.value(); };
    std::string getLocation() const { return m_location.value_or(""); };
    bool hasLocation() const { return m_location.has_value(); };
    std::optional<std::chrono::system_clock::time_point> getOptionalStartTime() { return m_startTime; };
    std::optional<std::chrono::system_clock::time_point> getOptionalEndTime() { return m_endTime; };
    bool isPersonal() const { return m_personal; };
    void setUserID(std::size_t userId);
    void setTitle(std::string title);
    void setStartDateAndTime(std::chrono::system_clock::time_point startTime);
    void setEndDateAndTime(std::chrono::system_clock::time_point endTime);
    void setPersonal(bool personal);
    void setLocation(std::string location);
    void setScheduleItemID(std::size_t eventID) noexcept { setPrimaryKey(eventID); };

/*
 * Required fields.
 */
    bool isMissingTitle() const noexcept { return (m_title.empty() || m_title.length() < MinimumTitleLength); };
    bool isMissingUserID() const noexcept { return m_userID == 0; };
    bool isMissingCreationDate() const noexcept { return !m_createdTimeStamp.has_value(); };
    bool isMissingStartTime() const noexcept { return !m_startTime.has_value(); };
    bool isMissingEndTime() const noexcept { return !m_endTime.has_value(); };

/*
 * Operators
 */
    bool operator==(ScheduleItemModel& other)
    {
        return diffScheduleItem(other);
    }

    friend std::ostream& operator<<(std::ostream& os, const ScheduleItemModel& scheduleItem)
    {
        os << scheduleItem.commonCoreVariablesOutput();
        constexpr const char* outFmtStr = "\t{}: {}\n";
        os << std::format(outFmtStr, "User ID", scheduleItem.m_userID);
        os << std::format(outFmtStr, "Title", scheduleItem.m_title);
        os << std::format(outFmtStr, "Start Date and Time", scheduleItem.m_startTime.value_or(std::chrono::system_clock::now()));
        os << std::format(outFmtStr, "End Date and Time", scheduleItem.m_endTime.value_or(std::chrono::system_clock::now()));
        os << std::format(outFmtStr, "Personal", (scheduleItem.m_personal? "TRUE": "FALSE"));
        os << std::format(outFmtStr, "location", scheduleItem.getLocation());

        os << "Optional Fields\n";

        return os;
    };


protected:
    bool diffScheduleItem(ScheduleItemModel& other);
    virtual std::string formatInsertStatement() override;
    virtual std::string formatUpdateStatement() override;
    virtual std::string formatDeleteStatement() override;
    void initRequiredFields() override;

#if 0
/*
 * Unit testing, self testing.
 */
    virtual void selfTestResetAllValues() noexcept override;
    virtual TestStatus testAllInsertFailures() override;
    virtual TestStatus testEqualityOperator() noexcept override;
    virtual void testOutput() noexcept override;

    virtual std::vector<ExceptionTestElement> initExceptionTests() noexcept override;
    virtual TestStatus testExceptionInsert() noexcept override;
    virtual TestStatus testExceptionUpdate() noexcept override;
    virtual TestStatus testExceptionHide() noexcept override;

    virtual std::vector<AttributeTestFunction> initAttributeAccessTests() noexcept override;
    TestStatus testScheduleItemIDAccess() noexcept;
    TestStatus testUserIDAccess() noexcept;
    TestStatus testTitleAccess() noexcept;
    TestStatus testStartTimeAccess() noexcept;
    TestStatus testOptionalStartTimeAccess() noexcept;
    TestStatus testEndTimeAccess() noexcept;
    TestStatus testOptionalEndTimeAccess() noexcept;
    TestStatus testCreationTimeStampAccess() noexcept;
    TestStatus testLastUpDateTimeStampAccess() noexcept;
    TestStatus testLocationAccess() noexcept;
    TestStatus testPersonalAccess() noexcept;
    TestStatus testLastModifiedByUserAccess() noexcept;
#endif
/*
 * Model Specific Attributes
 */
    std::size_t m_userID;
    std::string m_title;
/*
 * startTime and endTime are not optional in the database, We are using
 * std::optional for those 2 fields to remove errors in valgrind and possible
 * exceptions in some compilers.
 */
    std::optional<std::chrono::system_clock::time_point> m_startTime;
    std::optional<std::chrono::system_clock::time_point> m_endTime;
    bool m_personal;
    std::optional<std::string> m_location;

    static const std::size_t MinimumTitleLength = 3;
};

using ScheduleItemModel_shp = std::shared_ptr<ScheduleItemModel>;

#endif // SCHEDULEITEMMODEL_H_


