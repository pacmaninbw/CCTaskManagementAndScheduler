#ifndef UNIT_TEST_ORGANIZATIONMODEL_H_
#define UNIT_TEST_ORGANIZATIONMODEL_H_

// Project Header Files
#include "OrganizationModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_OrganizationModel : public OrganizationModel
{
public:
// Member variables from CoreDBInterface or ModelDBInterface
    using OrganizationModel::m_primaryKey;
    using OrganizationModel::m_errorMessages;
    using OrganizationModel::m_dbConnection;
    using OrganizationModel::m_verboseOutput;
    using OrganizationModel::m_forceError;
    using OrganizationModel::m_forceException;
    using OrganizationModel::m_selfTest;
    using OrganizationModel::m_showTimeStamps;
    using OrganizationModel::m_formatOpts;
    using OrganizationModel::m_lastModifiedByUser;
    using OrganizationModel::m_createdTimeStamp;
    using OrganizationModel::m_lastUpdateTimeStamp;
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

TEST_CASE("Unit Test OrganizationModel::setOrganizationId") {
    unit_test_OrganizationModel unitTestOrg;

    std::size_t testValue = 1;
    unitTestOrg.setOrganizationId(testValue);
    CHECK(unitTestOrg.m_primaryKey == testValue);
}

#endif // UNIT_TEST_ORGANIZATIONMODEL_H_
