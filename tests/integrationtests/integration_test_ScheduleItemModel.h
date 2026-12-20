#ifndef INTEGRATION_TEST_SCHEDULEITEMMODEL_H_
#define INTEGRATION_TEST_SCHEDULEITEMMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "ScheduleItemModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_ScheduleItemModel : public ScheduleItemModel
{
public:
// Member variables from CoreDBInterface or ModelDBInterface
    using ScheduleItemModel::m_primaryKey;
    using ScheduleItemModel::m_errorMessages;
    using ScheduleItemModel::m_dbConnection;
    using ScheduleItemModel::m_verboseOutput;
    using ScheduleItemModel::m_forceException;
    using ScheduleItemModel::m_unitTest;
    using ScheduleItemModel::m_showTimeStamps;
    using ScheduleItemModel::m_formatOpts;
    using ScheduleItemModel::m_lastModifiedByUser;
    using ScheduleItemModel::m_createdTimeStamp;
    using ScheduleItemModel::m_lastUpdateTimeStamp;
};

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL "1 Sanity Check")
{
    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    integration_test_ScheduleItemModel integrationTestEvent;

    REQUIRE(integrationTestEvent.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestEvent.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestEvent.m_dbConnection.database == "test_ptsdb");
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "1 Unit Test ScheduleItemModel attribute access")
{
    integration_test_ScheduleItemModel integrationTestEvent;

    SUBCASE(INTEGRATION_TEST_ID_EVENTMODEL "1.1 ScheduleItemModel ID access")
    {
        std::size_t testValue = 1;
        integrationTestEvent.setScheduleItemID(testValue);
        REQUIRE_EQ(integrationTestEvent.m_primaryKey, testValue);
        REQUIRE_EQ(integrationTestEvent.getScheduleItemID(), testValue);
    }

}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "2 Test ScheduleItemModel Insert")
{
//    integration_test_ScheduleItemModel integrationTestEvent;

}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "3 Unit Test ScheduleItemModel update")
{
  
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "4 Unit Test ScheduleItemModel delete")
{
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "6 Test ScheduleItemModel save function")
{
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "7 Test Equality Operator")
{
}

TEST_CASE(INTEGRATION_TEST_ID_EVENTMODEL "9 Test second constructor, the data base side constructor")
{
}

#endif // INTEGRATION_TEST_SCHEDULEITEMMODEL_H_

