#ifndef INTEGRATION_TEST_ORGANIZATIONMODEL_H_
#define INTEGRATION_TEST_ORGANIZATIONMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "OrganizationModel.h"
#include "OrganizationQueryProcessor.h"
#include "UserModel.h"
#include "UserQueryProcessor.h"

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

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL "2 Create and insert an organizations")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");
    if (userOne == nullptr)
    {
        userOne = std::make_shared<UserModel>();
        userOne->setLastName("One");
        userOne->setFirstName("User");
        userOne->setMiddleInitial("P");
        userOne->setEmail("UserOne@gmail.com");
        userOne->autoGenerateLoginAndPassword();
        if (!userOne->insert())
        {
            std::cerr << "Can't find or create userOne " << userOne->getAllErrorMessages() << std::endl; 
        }
    }
    REQUIRE(userOne->isInDataBase());

    UserModel_shp userTwo = userFinder.getUserByFullName("Doe", "John", "Q");
    if (userTwo == nullptr)
    {
        userTwo = std::make_shared<UserModel>();
        userTwo->setLastName("Doe");
        userTwo->setFirstName("John");
        userTwo->setMiddleInitial("Q");
        userTwo->setEmail("johndoe@gmail.com");
        userTwo->autoGenerateLoginAndPassword();
        if (!userTwo->insert())
        {
            std::cerr << "Can't find or create userTwo " << userTwo->getAllErrorMessages() << std::endl;
        }
    }
    REQUIRE(userTwo->isInDataBase());

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL"2.1 Organization ID insert with minimum arguements")
    {
        OrganizationModel TestOrg1;

        TestOrg1.setOrganizationName("TestOrg1");
        TestOrg1.setEmailAddress("TestOrg1@gmail.com");
        TestOrg1.setPhoneNumber("(800) 555-1212");
        TestOrg1.setPrimaryContactUserId(userOne->getUserID());
        TestOrg1.setSecondaryContactUserId(userTwo->getUserID());
        TestOrg1.setCreatedTimeStamp(common::TestTimeStampValue);
        TestOrg1.setLastModifiedTimeStamp(common::TestTimeStampValue);
        bool wasInserted = TestOrg1.insert();
        if (!wasInserted)
        {
            std::cerr << "TestOrg1 insertion failed " << TestOrg1.getAllErrorMessages() << std::endl;
        }
        REQUIRE(wasInserted);
        REQUIRE(TestOrg1.isInDataBase());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL"2.2 Organization ID insert with all arguements")
    {
        OrganizationModel allFieldsFilled;

        allFieldsFilled.setOrganizationName("AllFieldsFilled");
        allFieldsFilled.setEmailAddress("AllFieldsFilled@gmail.com");
        allFieldsFilled.setPhoneNumber("(800) 555-1313");
        allFieldsFilled.setPrimaryContactUserId(userOne->getUserID());
        allFieldsFilled.setSecondaryContactUserId(userTwo->getUserID());
        allFieldsFilled.setCreatedTimeStamp(common::TestTimeStampValue);
        allFieldsFilled.setLastModifiedTimeStamp(common::TestTimeStampValue);
        allFieldsFilled.setAddressLine1("9999 Any Street");
        allFieldsFilled.setAddressLine2("Suite 101");
        allFieldsFilled.setCity("Los Angeles");
        allFieldsFilled.setPostalCode("90049");
        allFieldsFilled.setStateOrProvince("California");
        allFieldsFilled.setNation("USA");
        allFieldsFilled.setLastModifiedBy(userTwo->getUserID());

        REQUIRE(allFieldsFilled.insert());
        REQUIRE(allFieldsFilled.isInDataBase());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL"3 Retrieve organizations from database.")
{
    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL"3.1 Get all organizations.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.getAllOrganizations();

        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.2 Get all organizations where user one is the primary contact.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.findOrganizationsByPrimaryContactName("User", "One", "P");

        REQUIRE_FALSE(allOrganizations.empty());
    }
}

#endif // INTEGRATION_TEST_ORGANIZATIONMODEL_H_
