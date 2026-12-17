#ifndef INTEGRATION_TEST_ORGANIZATIONMODEL_H_
#define INTEGRATION_TEST_ORGANIZATIONMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "OrganizationModel.h"
#include "OrganizationQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class integration_test_OrganizationModel : public OrganizationModel
{
public:
    integration_test_OrganizationModel()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    // Member variables from CoreDBInterface or ModelDBInterface
    using OrganizationModel::m_createdTimeStamp;
    using OrganizationModel::m_dbConnection;
    using OrganizationModel::m_errorMessages;
    using OrganizationModel::m_forceError;
    using OrganizationModel::m_forceException;
    using OrganizationModel::m_formatOpts;
    using OrganizationModel::m_lastModifiedByUser;
    using OrganizationModel::m_lastUpdateTimeStamp;
    using OrganizationModel::m_primaryKey;
    using OrganizationModel::m_selfTest;
    using OrganizationModel::m_showTimeStamps;
    using OrganizationModel::m_verboseOutput;
    // Member variables from OrganizationModel
    using OrganizationModel::m_organizationName;
    using OrganizationModel::m_email;
    using OrganizationModel::m_phoneNumber;
    using OrganizationModel::m_primaryContactUser;
    using OrganizationModel::m_secondaryContactUser;
    using OrganizationModel::m_addressLine1;
    using OrganizationModel::m_addressLine2;
    using OrganizationModel::m_city;
    using OrganizationModel::m_postalCode;
    using OrganizationModel::m_stateOrProvince;
    using OrganizationModel::m_nation;
    using OrganizationModel::m_parentOrganization;
};

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL "1 Sanity Check")
{
    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    integration_test_OrganizationModel integrationTestOrg;

    REQUIRE(integrationTestOrg.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestOrg.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestOrg.m_dbConnection.database == "test_ptsdb");
}

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL "2 Create and insert an organization")
{
    integration_test_OrganizationModel integrationTestOrg;

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL"2.1 Organization ID access")
    {
    }

}

#endif // INTEGRATION_TEST_ORGANIZATIONMODEL_H_
