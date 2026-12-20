#ifndef UNIT_TEST_ORGANIZATIONMODEL_H_
#define UNIT_TEST_ORGANIZATIONMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "OrganizationModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_OrganizationModel : public OrganizationModel
{
public:
    unit_test_OrganizationModel()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_unitTest = true;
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
    using OrganizationModel::m_unitTest;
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

TEST_CASE(UNIT_TEST_ID_ORGMODEL"1 Unit Test OrganizationModel attribute access")
{
    unit_test_OrganizationModel unitTestOrg;

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.1 Organization ID access")
    {
        REQUIRE_EQ(unitTestOrg.m_unitTest, true);

        std::size_t testValue = 1;
        unitTestOrg.setOrganizationId(testValue);
        REQUIRE_EQ(unitTestOrg.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestOrg.getOrganizationId(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.2 Organization name")
    {
        std::string testOrgName("Any organization name up to 255 characters, Inc.");
        unitTestOrg.setOrganizationName(testOrgName);
        REQUIRE_EQ(unitTestOrg.m_organizationName, testOrgName);
        REQUIRE_EQ(unitTestOrg.getOrganizationName(), testOrgName);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.3 Organization email address")
    {
        std::string testEmail("Any_organization_email_up_to 255-characters@gmail.com");
        unitTestOrg.setEmailAddress(testEmail);
        REQUIRE_EQ(unitTestOrg.m_email, testEmail);
        REQUIRE_EQ(unitTestOrg.getEmailAddress(), testEmail);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.4 Organization contact phone number")
    {
        std::string testPhoneNumber("Any_organization_phone number");
        unitTestOrg.setPhoneNumber(testPhoneNumber);
        REQUIRE_EQ(unitTestOrg.m_phoneNumber, testPhoneNumber);
        REQUIRE_EQ(unitTestOrg.getPhoneNumber(), testPhoneNumber);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.5 Primary contact user id")
    {
        std::size_t primaryContactUserId = 1;
        unitTestOrg.setPrimaryContactUserId(primaryContactUserId);
        REQUIRE_EQ(unitTestOrg.m_primaryContactUser, primaryContactUserId);
        REQUIRE_EQ(unitTestOrg.getPrimaryContactUserId(), primaryContactUserId);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.6 Secondary contact user id")
    {
        std::size_t secondaryContactUserId = 2;
        unitTestOrg.setSecondaryContactUserId(secondaryContactUserId);
        REQUIRE_EQ(unitTestOrg.m_secondaryContactUser, secondaryContactUserId);
        REQUIRE_EQ(unitTestOrg.getSecondaryContactUserId(), secondaryContactUserId);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.7 Address Line 1 access")
    {
        std::string testValue("Any street address up to 255 characters.");
        unitTestOrg.setAddressLine1(testValue);
        REQUIRE(unitTestOrg.m_addressLine1.has_value());
        REQUIRE_EQ(unitTestOrg.m_addressLine1, testValue);
        REQUIRE_EQ(unitTestOrg.getAddressLine1(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.8 Address Line 2 access")
    {
        std::string testValue("Any additional street address up to 255 characters.");
        unitTestOrg.setAddressLine2(testValue);
        REQUIRE(unitTestOrg.m_addressLine2.has_value());
        REQUIRE_EQ(unitTestOrg.m_addressLine2, testValue);
        REQUIRE_EQ(unitTestOrg.getAddressLine2(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.9 City access")
    {
        std::string testValue("Any city name up to 127 characters.");
        unitTestOrg.setCity(testValue);
        REQUIRE(unitTestOrg.m_city.has_value());
        REQUIRE_EQ(unitTestOrg.m_city, testValue);
        REQUIRE_EQ(unitTestOrg.getCity(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.10 Postal code access")
    {
        std::string testValue("Any postal code up to 31 characters.");
        unitTestOrg.setPostalCode(testValue);
        REQUIRE(unitTestOrg.m_postalCode.has_value());
        REQUIRE_EQ(unitTestOrg.m_postalCode.value(), testValue);
        REQUIRE_EQ(unitTestOrg.getPostalCode(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.11 State or Province access")
    {
        std::string testValue("Any state or province up to 255 characters.");
        unitTestOrg.setStateOrProvince(testValue);
        REQUIRE(unitTestOrg.m_stateOrProvince.has_value());
        REQUIRE_EQ(unitTestOrg.m_stateOrProvince.value(), testValue);
        REQUIRE_EQ(unitTestOrg.getStateOrProvince(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.12 Nation access")
    {
        std::string testValue("Any nation up to 63 characters.");
        unitTestOrg.setNation(testValue);
        REQUIRE(unitTestOrg.m_nation.has_value());
        REQUIRE_EQ(unitTestOrg.m_nation.value(), testValue);
        REQUIRE_EQ(unitTestOrg.getNation(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.13 Parent Organization ID")
    {
        std::size_t testValue = 23;
        unitTestOrg.setParentOrganization(testValue);
        REQUIRE(unitTestOrg.m_parentOrganization.has_value());
        REQUIRE_EQ(unitTestOrg.m_parentOrganization.value(), testValue);
        REQUIRE_EQ(unitTestOrg.getParentOrganization(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.14 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestOrg.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestOrg.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestOrg.getCreatedTSValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.15 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestOrg.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestOrg.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestOrg.getLastModifiedValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.16 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestOrg.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestOrg.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestOrg.getLastModifiedBy(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"1.17 Get Model Name")
    {
        REQUIRE_EQ(unitTestOrg.getModelName(), "Organization");
    }
}

TEST_CASE(UNIT_TEST_ID_ORGMODEL"2 Test OrganizationModel Insert")
{
    unit_test_OrganizationModel unitTestOrg;

    std::chrono::system_clock::time_point timeStamp = common::TestTimeStampValue;

    unitTestOrg.setOrganizationName("Any organization name up to 255 characters, Inc.");
    unitTestOrg.setEmailAddress("Any_organization_email_up_to255-characters@gmail.com");
    unitTestOrg.setPhoneNumber("Any_organization_email_up_to255-characters@gmail.com");
    unitTestOrg.setPrimaryContactUserId(1);
    unitTestOrg.setSecondaryContactUserId(1);
    unitTestOrg.setAddressLine1("Any street address up to 255 characters.");
    unitTestOrg.setAddressLine2("Any additional street address up to 255 characters.");
    unitTestOrg.setCity("Any city name up to 127 characters.");
    unitTestOrg.setPostalCode("Any postal code up to 31 characters.");
    unitTestOrg.setStateOrProvince("Any state or province up to 255 characters.");
    unitTestOrg.setNation("Any nation up to 63 characters.");
    unitTestOrg.setParentOrganization(23);
    unitTestOrg.setLastModifiedBy(1);
    unitTestOrg.setCreatedTimeStamp(timeStamp);
    unitTestOrg.setLastModifiedTimeStamp(timeStamp);

    SUBCASE(UNIT_TEST_ID_ORGMODEL"2.1 Successful insertion")
    {
        REQUIRE_EQ(unitTestOrg.insert(), true);
    }

    if (unitTestOrg.m_verboseOutput)
    {
        unitTestOrg.m_showTimeStamps = true;
        std::cout << unitTestOrg << std::endl;
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"2.2 Force Exception")
    {
        unitTestOrg.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        unitTestOrg.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestOrg.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestOrg.m_verboseOutput)
        {
            std::cerr << unitTestOrg.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE(UNIT_TEST_ID_ORGMODEL"2.3 Missing Require Value")
    {
        unitTestOrg.m_forceException = false;
        unitTestOrg.m_primaryKey = 0;
        unitTestOrg.m_organizationName.clear();
        REQUIRE_FALSE(unitTestOrg.insert());
        std::string expectedError = "Missing Organization required Organization Name!";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestOrg.m_verboseOutput)
        {
            std::cerr << unitTestOrg.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"2.4 Already in database")
    {
        unitTestOrg.m_forceException = false;
        unitTestOrg.m_primaryKey = 0;
        unitTestOrg.setOrganizationId(1);
        REQUIRE_FALSE(unitTestOrg.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestOrg.m_verboseOutput)
        {
            std::cerr << unitTestOrg.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"2.5 Not modified")
    {
        unitTestOrg.m_forceException = false;
        unitTestOrg.m_primaryKey = 0;
        unitTestOrg.clearModified();
        REQUIRE_FALSE(unitTestOrg.insert());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestOrg.m_verboseOutput)
        {
            std::cerr << unitTestOrg.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_ORGMODEL"3 Unit Test OrganizationModel update")
{
    unit_test_OrganizationModel unitTestOrg;

    unitTestOrg.setOrganizationId(60);
    unitTestOrg.setOrganizationName("Any organization name up to 255 characters, Inc.");
    unitTestOrg.setEmailAddress("Any_organization_email_up_to255-characters@gmail.com");
    unitTestOrg.setPhoneNumber("Any_organization_email_up_to255-characters@gmail.com");
    unitTestOrg.setPrimaryContactUserId(1);
    unitTestOrg.setSecondaryContactUserId(1);
    unitTestOrg.setAddressLine1("Any street address up to 255 characters.");
    unitTestOrg.setAddressLine2("Any additional street address up to 255 characters.");
    unitTestOrg.setCity("Any city name up to 127 characters.");
    unitTestOrg.setPostalCode("Any postal code up to 31 characters.");
    unitTestOrg.setStateOrProvince("Any state or province up to 255 characters.");
    unitTestOrg.setNation("Any nation up to 63 characters.");
    unitTestOrg.setParentOrganization(23);
    unitTestOrg.setLastModifiedBy(1);
    unitTestOrg.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestOrg.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_ORGMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestOrg.update(), true);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"3.2 Force Exception")
    {
        unitTestOrg.m_forceException = true;
        REQUIRE_FALSE(unitTestOrg.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestOrg.m_verboseOutput)
        {
            std::cerr << unitTestOrg.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"3.3 Not modified")
    {
        unitTestOrg.m_forceException = false;
        unitTestOrg.clearModified();
        REQUIRE_FALSE(unitTestOrg.update());
        std::string expectedError = " not modified!";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestOrg.m_verboseOutput)
        {
            std::cerr << unitTestOrg.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE(UNIT_TEST_ID_ORGMODEL"4 Unit Test OrganizationModel delete")
{
    unit_test_OrganizationModel unitTestOrg;

    unitTestOrg.setOrganizationId(60);
    unitTestOrg.setOrganizationName("Any organization name up to 255 characters, Inc.");
    unitTestOrg.setEmailAddress("Any_organization_email_up_to255-characters@gmail.com");
    unitTestOrg.setPhoneNumber("Any_organization_email_up_to255-characters@gmail.com");
    unitTestOrg.setPrimaryContactUserId(1);
    unitTestOrg.setSecondaryContactUserId(1);
    unitTestOrg.setAddressLine1("Any street address up to 255 characters.");
    unitTestOrg.setAddressLine2("Any additional street address up to 255 characters.");
    unitTestOrg.setCity("Any city name up to 127 characters.");
    unitTestOrg.setPostalCode("Any postal code up to 31 characters.");
    unitTestOrg.setStateOrProvince("Any state or province up to 255 characters.");
    unitTestOrg.setNation("Any nation up to 63 characters.");
    unitTestOrg.setParentOrganization(23);
    unitTestOrg.setLastModifiedBy(1);
    unitTestOrg.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestOrg.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE(UNIT_TEST_ID_ORGMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestOrg.hide(1), true);
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"4.2 Force Exception")
    {
        unitTestOrg.m_forceException = true;
        REQUIRE_FALSE(unitTestOrg.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGMODEL"4.3 Not in database")
    {
        unitTestOrg.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestOrg.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestOrg.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(UNIT_TEST_ID_ORGMODEL"5 Test Equality Operator")
{
    unit_test_OrganizationModel primary;
    unit_test_OrganizationModel other;

    primary.setOrganizationId(60);
    primary.setOrganizationName("Any organization name up to 255 characters, Inc.");
    primary.setEmailAddress("Any_organization_email_up_to255-characters@gmail.com");
    primary.setPhoneNumber("Any_organization_email_up_to255-characters@gmail.com");
    primary.setPrimaryContactUserId(1);
    primary.setSecondaryContactUserId(1);
    primary.setAddressLine1("Any street address up to 255 characters.");
    primary.setAddressLine2("Any additional street address up to 255 characters.");
    primary.setCity("Any city name up to 127 characters.");
    primary.setPostalCode("Any postal code up to 31 characters.");
    primary.setStateOrProvince("Any state or province up to 255 characters.");
    primary.setNation("Any nation up to 63 characters.");
    primary.setParentOrganization(23);
    primary.setLastModifiedBy(1);
    primary.setCreatedTimeStamp(common::TestTimeStampValue);
    primary.setLastModifiedTimeStamp(common::TestTimeStampValue);

    other = primary;
    bool equality_test = primary == other;
    REQUIRE(equality_test);

    other.setOrganizationId(1);
    equality_test = primary == other;
    REQUIRE_FALSE(equality_test);
}

TEST_CASE(UNIT_TEST_ID_ORGMODEL"6 Test second constructor, the data base side constructor")
{
    OrganizationDbQueryValues existingDataBaseDat;
    existingDataBaseDat.id_organization = 3;
    existingDataBaseDat.organization_name = "Any organization name up to 255 characters, Inc.";
    existingDataBaseDat.email_address = "Any_organization_email_up_to 255 characters@gmail.com";
    existingDataBaseDat.phone_number = "Any_organization_phone number";
    existingDataBaseDat.primary_contact_user = 23;
    existingDataBaseDat.secondary_contact_user = 24;
    existingDataBaseDat.created_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    OrganizationModel_shp unitTestexistingData = std::make_shared<OrganizationModel>(existingDataBaseDat);
    REQUIRE(unitTestexistingData != nullptr);
    REQUIRE_EQ(unitTestexistingData->getOrganizationId(), static_cast<std::size_t>(existingDataBaseDat.id_organization));
    REQUIRE_EQ(unitTestexistingData->getOrganizationName(), existingDataBaseDat.organization_name);
    REQUIRE_EQ(unitTestexistingData->getEmailAddress(), existingDataBaseDat.email_address);
    REQUIRE_EQ(unitTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user.value()));
}

#endif // UNIT_TEST_ORGANIZATIONMODEL_H_
