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
#include <vector>

class integration_test_OrganizationModel : public OrganizationModel
{
public:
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
    using OrganizationModel::m_unitTest;
    using OrganizationModel::m_showTimeStamps;
    using OrganizationModel::m_verboseOutput;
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

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL"2.1 Organization ID insert with minimum arguements plus time stamps")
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

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "2.3 Organization ID insert with minimum arguements no time stamps")
    {
        OrganizationModel noTimeStamp;

        noTimeStamp.setOrganizationName("noTimeStamp");
        noTimeStamp.setEmailAddress("noTimeStamp@gmail.com");
        noTimeStamp.setPhoneNumber("(800) 555-1414");
        noTimeStamp.setPrimaryContactUserId(userOne->getUserID());
        noTimeStamp.setSecondaryContactUserId(userTwo->getUserID());

        REQUIRE(noTimeStamp.insert());
        REQUIRE(noTimeStamp.isInDataBase());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL"3 Retrieve organizations from database.")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.1 Get all organizations.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.getAllOrganizations();

        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.2 Get all organizations where user one is the primary contact using the user name.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.findOrganizationsByPrimaryContactName(
            userOne->getFirstName(), userOne->getLastName(), userOne->getMiddleInitial());

        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.3 Get all organizations where user one is the primary contact using the user ID.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.findOrganizationsByPrimaryContactID(userOne->getUserID());

        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.4 Get all organizations with the same organization name.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.findOrganizationsByName("TestOrg1");

        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.5 Get all organizations added within a date range.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.getAllOrganizationsAddedBetween(common::TestDateRangeStartValue, common::TestDateRangeEndValue);

        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.6 Get all organizations added on a specific date.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.getAnyOrganizationsAddedOnDate(common::TestDateValue);
        REQUIRE_FALSE(allOrganizations.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "3.7 Get all organizations modified on a specific date.")
    {
        OrganizationQueryProcessor organizationQueryProcessor;
        OrganizationList allOrganizations = organizationQueryProcessor.getAnyOrganizationsModifiedOnDate(common::TestDateValue);
        REQUIRE_FALSE(allOrganizations.empty());
    }
}

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL"4 Test modifying an OrganizationModel.")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");
    UserModel_shp userTwo = userFinder.getUserByFullName("Doe", "John", "Q");

    OrganizationModel testModify;

    testModify.setOrganizationName("TestModify");
    testModify.setEmailAddress("TestModify@gmail.com");
    testModify.setPhoneNumber("(800) 555-1515");
    testModify.setPrimaryContactUserId(userOne->getUserID());
    testModify.setSecondaryContactUserId(userTwo->getUserID());

    REQUIRE(testModify.insert());
    REQUIRE(testModify.isInDataBase());

    std::size_t testModifyOrgID = testModify.getOrganizationId();
    OrganizationQueryProcessor organizationQueryProcessor;

    OrganizationModel_shp modifyMe = organizationQueryProcessor.getOrganizationById(testModifyOrgID);
    modifyMe->setAddressLine1("1919 Modify Way");
    modifyMe->setCity("Los Angeles");
    modifyMe->setPostalCode("90049");
    modifyMe->setStateOrProvince("California");
    modifyMe->setNation("USA");
    REQUIRE(modifyMe->save());

    OrganizationModel_shp IWasModified = organizationQueryProcessor.getOrganizationById(modifyMe->getOrganizationId());
    bool orgsAreEquivalent = *modifyMe == *IWasModified;
    REQUIRE(orgsAreEquivalent);
}

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL"5 Delete an organization")
{
    UserQueryProcessor userFinder;
    UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");

    OrganizationQueryProcessor organizationQueryProcessor;
    OrganizationList allActiveOrganizations = organizationQueryProcessor.getAllActiveOrganizations();
    REQUIRE_FALSE(allActiveOrganizations.empty());

    std::size_t itemToHideIndex = allActiveOrganizations.size() > 3 ? allActiveOrganizations.size() - 2 : allActiveOrganizations.size() - 1;
    OrganizationModel_shp organizationToDelete = allActiveOrganizations[itemToHideIndex];

    REQUIRE(organizationToDelete->hide(userOne->getUserID()));
    REQUIRE(organizationToDelete->isDeleted());

    OrganizationList alteredList = organizationQueryProcessor.getAllActiveOrganizations();
    REQUIRE((alteredList.size() < allActiveOrganizations.size()));

    auto foundDeletedOrganization = [&](OrganizationModel_shp item)
    { return item->getOrganizationId() == organizationToDelete->getOrganizationId(); };

    REQUIRE(std::find_if(alteredList.begin(), alteredList.end(), foundDeletedOrganization) == alteredList.end());

    OrganizationList deletedList = organizationQueryProcessor.getAllDeletedOrganizations();
    REQUIRE_FALSE(deletedList.empty());

    REQUIRE_FALSE(std::find_if(deletedList.begin(), deletedList.end(), foundDeletedOrganization) == deletedList.end());
}

TEST_CASE(INTEGRATION_TEST_ID_ORGMODEL"6 Set parent organization.")
{
    OrganizationQueryProcessor organizationFinder;
    OrganizationList activeOrganizations = organizationFinder.getAllActiveOrganizations();

    OrganizationModel_shp notFirstOrg;
    for (auto org: activeOrganizations)
    {
        if (org->getOrganizationId() > 1)
        {
            notFirstOrg = org;
            break;
        }
    }

    REQUIRE(notFirstOrg != nullptr);

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL"6.1 Positive path")
    {
        notFirstOrg->setParentOrganization(1);
        notFirstOrg->setLastModifiedBy(1);
        REQUIRE(notFirstOrg->update());

        notFirstOrg->setParentOrganization(0);
        REQUIRE(notFirstOrg->update());
    }

    SUBCASE(INTEGRATION_TEST_ID_ORGMODEL "6.2 Negative path")
    {
        notFirstOrg->setParentOrganization(1);
        REQUIRE_THROWS_MESSAGE(notFirstOrg->setParentOrganization(notFirstOrg->getOrganizationId()),
            "Parent OrganizationModel ID can't be same as current Task id");
    }
}

#endif // INTEGRATION_TEST_ORGANIZATIONMODEL_H_
