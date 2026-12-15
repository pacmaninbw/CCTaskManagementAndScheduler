#ifndef INTEGRATION_TEST_USERMODEL_H_
#define INTEGRATION_TEST_USERMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "UserModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

// Test fixture to expose protected variables to integration testing.
class integration_test_UserModel : public UserModel
{
public:
    integration_test_UserModel()
    {
        // Since this is integration testing, set m_selfTest to true, this prevents
        // the generated code from being executed and stored in the database.
        setSelfTest(true);
    }
// Member variables from CoreDBInterface or ModelDBInterface
    using UserModel::m_primaryKey;
    using UserModel::m_errorMessages;
    using UserModel::m_dbConnection;
    using UserModel::m_verboseOutput;
    using UserModel::m_forceError;
    using UserModel::m_forceException;
    using UserModel::m_selfTest;
    using UserModel::m_showTimeStamps;
    using UserModel::m_formatOpts;
    using UserModel::m_lastModifiedByUser;
    using UserModel::m_createdTimeStamp;
    using UserModel::m_lastUpdateTimeStamp;
// Members variables from user
    using UserModel::m_lastName;
    using UserModel::m_firstName;
    using UserModel::m_middleInitial;
    using UserModel::m_email;
    using UserModel::m_loginName;
    using UserModel::m_password;
    using UserModel::m_preferences;
    using UserModel::m_lastLogin;
    using UserModel::m_organizationId;
};

TEST_CASE("C1 Unit Test UserModel attribute access")
{
    integration_test_UserModel integrationTestUser;

    SUBCASE("C1.1 User ID access")
    {
        REQUIRE_EQ(integrationTestUser.m_selfTest, true);

        std::size_t testValue = 1;
        integrationTestUser.setUserID(testValue);
        REQUIRE_EQ(integrationTestUser.m_primaryKey, testValue);
        REQUIRE_EQ(integrationTestUser.getUserID(), testValue);
    }

    SUBCASE("C1.2 Last Name Access")
    {
        std::string testValue("AnyLastName");
        integrationTestUser.setLastName(testValue);
        REQUIRE_EQ(integrationTestUser.m_lastName, testValue);
        REQUIRE_EQ(integrationTestUser.getLastName(), testValue);
    }

    SUBCASE("C1.3 First Name Access")
    {
        std::string testValue("AnyFirstName");
        integrationTestUser.setFirstName(testValue);
        REQUIRE_EQ(integrationTestUser.m_firstName, testValue);
        REQUIRE_EQ(integrationTestUser.getFirstName(), testValue);
    }

    SUBCASE("C1.4 Login Name Access")
    {
        std::string testValue("AnyLoginName");
        integrationTestUser.setLoginName(testValue);
        REQUIRE_EQ(integrationTestUser.m_loginName, testValue);
        REQUIRE_EQ(integrationTestUser.getLoginName(), testValue);
    }

    SUBCASE("C1.5 Password Access")
    {
        std::string testValue("AnyPassword");
        integrationTestUser.setPassword(testValue);
        REQUIRE_EQ(integrationTestUser.m_password, testValue);
        REQUIRE_EQ(integrationTestUser.getPassword(), testValue);
    }

    SUBCASE("C1.6 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestUser.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestUser.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestUser.getCreatedTSValue(), testValue);
    }

    SUBCASE("C1.7 Last Login Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestUser.setLastLogin(testValue);
        REQUIRE_EQ(integrationTestUser.m_lastLogin.value(), testValue);
        REQUIRE_EQ(integrationTestUser.getLastLogin(), testValue);
    }

    SUBCASE("C1.8 Email Access")
    {
        std::string testValue("AnyEmail");
        integrationTestUser.setEmail(testValue);
        REQUIRE_EQ(integrationTestUser.m_email, testValue);
        REQUIRE_EQ(integrationTestUser.getEmail(), testValue);
    }

    SUBCASE("C1.9 Organization ID Access")
    {
        std::size_t testValue = 22;
        integrationTestUser.setOrganizationID(testValue);
        REQUIRE_EQ(integrationTestUser.m_organizationId, testValue);
        REQUIRE_EQ(integrationTestUser.getOrganizationID(), testValue);
    }

    SUBCASE("C1.10 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        integrationTestUser.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(integrationTestUser.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(integrationTestUser.getLastModifiedValue(), testValue);
    }

    SUBCASE("C1.11 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        integrationTestUser.setLastModifiedBy(testValue);
        REQUIRE_EQ(integrationTestUser.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(integrationTestUser.getLastModifiedBy(), testValue);
    }

    SUBCASE("C1.12 Get Model Name")
    {
        REQUIRE_EQ(integrationTestUser.getModelName(), "User");
    }
}

TEST_CASE("C2 Test UserModel Insert")
{
    integration_test_UserModel integrationTestUser;

    integrationTestUser.setLastName("AnyLastName");
    integrationTestUser.setFirstName("AnyFirstName");
    integrationTestUser.setMiddleInitial("A");
    integrationTestUser.setEmail("AnyEmail@AnyDomain.dom");
    integrationTestUser.setPassword("AnyPassword");
    integrationTestUser.setLoginName("AnyLoginName");
    integrationTestUser.setLastModifiedBy(1);
    integrationTestUser.setLastLogin(common::TestTimeStampValue);
    integrationTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE("C2.1 Successful insertion")
    {
        REQUIRE_EQ(integrationTestUser.insert(), true);
    }

    if (integrationTestUser.m_verboseOutput)
    {
        integrationTestUser.m_showTimeStamps = true;
        std::cout << integrationTestUser << std::endl;
    }

    SUBCASE("C2.2 Force Exception")
    {
        integrationTestUser.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        integrationTestUser.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestUser.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestUser.m_verboseOutput)
        {
            std::cerr << integrationTestUser.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE("C2.3 Missing Require Value")
    {
        integrationTestUser.m_forceException = false;
        integrationTestUser.m_primaryKey = 0;
        integrationTestUser.m_lastName.clear();
        REQUIRE_FALSE(integrationTestUser.insert());
        std::string expectedError = "Missing User required Last Name!";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestUser.m_verboseOutput)
        {
            std::cerr << integrationTestUser.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE("C2.4 Already in database")
    {
        integrationTestUser.m_forceException = false;
        integrationTestUser.m_primaryKey = 0;
        integrationTestUser.setUserID(1);
        REQUIRE_FALSE(integrationTestUser.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestUser.m_verboseOutput)
        {
            std::cerr << integrationTestUser.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE("C2.5 Not modified")
    {
        integrationTestUser.m_forceException = false;
        integrationTestUser.m_primaryKey = 0;
        integrationTestUser.clearModified();
        REQUIRE_FALSE(integrationTestUser.insert());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestUser.m_verboseOutput)
        {
            std::cerr << integrationTestUser.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE("C3 Unit Test UserModel update")
{
    integration_test_UserModel integrationTestUser;

    integrationTestUser.setUserID(1);
    integrationTestUser.setLastName("AnyLastName");
    integrationTestUser.setFirstName("AnyFirstName");
    integrationTestUser.setMiddleInitial("A");
    integrationTestUser.setEmail("AnyEmail@AnyDomain.dom");
    integrationTestUser.setPassword("AnyPassword");
    integrationTestUser.setLoginName("AnyLoginName");
    integrationTestUser.setLastModifiedBy(1);
    integrationTestUser.setLastLogin(common::TestTimeStampValue);
    integrationTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE("C3.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestUser.update(), true);
    }

    SUBCASE("C3.2 Force Exception")
    {
        integrationTestUser.m_forceException = true;
        REQUIRE_FALSE(integrationTestUser.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestUser.m_verboseOutput)
        {
            std::cerr << integrationTestUser.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE("C3.3 Not modified")
    {
        integrationTestUser.m_forceException = false;
        integrationTestUser.clearModified();
        REQUIRE_FALSE(integrationTestUser.update());
        std::string expectedError = " not modified!";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (integrationTestUser.m_verboseOutput)
        {
            std::cerr << integrationTestUser.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE("C4 Unit Test UserModel delete")
{
    integration_test_UserModel integrationTestUser;

    integrationTestUser.setUserID(1);
    integrationTestUser.setLastName("AnyLastName");
    integrationTestUser.setFirstName("AnyFirstName");
    integrationTestUser.setMiddleInitial("A");
    integrationTestUser.setEmail("AnyEmail@AnyDomain.dom");
    integrationTestUser.setPassword("AnyPassword");
    integrationTestUser.setLoginName("AnyLoginName");
    integrationTestUser.setLastModifiedBy(1);
    integrationTestUser.setLastLogin(common::TestTimeStampValue);
    integrationTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE("C4.1 Successful modification")
    {
        REQUIRE_EQ(integrationTestUser.hide(1), true);
    }

    SUBCASE("C4.2 Force Exception")
    {
        integrationTestUser.m_forceException = true;
        REQUIRE_FALSE(integrationTestUser.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE("C4.3 Not in database")
    {
        integrationTestUser.m_primaryKey = 0;
        REQUIRE_FALSE(integrationTestUser.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE("C5 Unit Test User Model automatic user name generation")
{
    integration_test_UserModel integrationTestUser;

    integrationTestUser.setLastName("AnyLastName");
    integrationTestUser.setFirstName("AnyFirstName");
    integrationTestUser.setMiddleInitial("A");
    integrationTestUser.setEmail("AnyEmail@AnyDomain.dom");
    integrationTestUser.setLastModifiedBy(1);
    integrationTestUser.setLastLogin(common::TestTimeStampValue);
    integrationTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    std::string testValue(integrationTestUser.getLastName());
    testValue += integrationTestUser.getFirstName();
    testValue += integrationTestUser.getMiddleInitial();

    SUBCASE("C5.1 Generate user name and password")
    {
        integrationTestUser.autoGenerateLoginAndPassword();
        REQUIRE_EQ(testValue, integrationTestUser.getLoginName());
        REQUIRE_EQ(testValue, integrationTestUser.getPassword());
        bool insertPassed = integrationTestUser.insert();
        if (!insertPassed)
        {
            std::cerr << "integrationTestUser.m_selfTest = " << (integrationTestUser.m_selfTest? "TRUE": "FALSE") << std::endl;
            std::cerr << "Insert Failed " << integrationTestUser.getAllErrorMessages() << std::endl;
        }
        CHECK_EQ(true, insertPassed);
    }

    SUBCASE("C5.2 Generate user name and password")
    {
        integrationTestUser.setPassword("AnyPassword");
        integrationTestUser.setLoginName("AnyLoginName");
        integrationTestUser.autoGenerateLoginAndPassword();
        REQUIRE_EQ("AnyLoginName", integrationTestUser.getLoginName());
        REQUIRE_EQ("AnyPassword", integrationTestUser.getPassword());
        bool insertPassed = integrationTestUser.insert();
        if (!insertPassed)
        {
            std::cerr << "integrationTestUser.m_selfTest = " << (integrationTestUser.m_selfTest? "TRUE": "FALSE") << std::endl;
            std::cerr << "Insert Failed " << integrationTestUser.getAllErrorMessages() << std::endl;
        }
        REQUIRE_EQ(true, insertPassed);
    }
}

TEST_CASE("C6 Test UserModel save function")
{
    integration_test_UserModel integrationTestUser;

    integrationTestUser.setLastName("AnyLastName");
    integrationTestUser.setFirstName("AnyFirstName");
    integrationTestUser.setMiddleInitial("A");
    integrationTestUser.setEmail("AnyEmail@AnyDomain.dom");

    SUBCASE("C6.1 Missing Require values")
    {
        REQUIRE_FALSE(integrationTestUser.save());
        std::string expectedError = "Missing User required ";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE("C6.2 Not Modified")
    {
        integrationTestUser.clearModified();
        REQUIRE_FALSE(integrationTestUser.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(integrationTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE("C6.3 should insert")
    {
        integrationTestUser.autoGenerateLoginAndPassword();
        REQUIRE(integrationTestUser.save());
    }

    SUBCASE("C6.4 should update")
    {
        integrationTestUser.autoGenerateLoginAndPassword();
        integrationTestUser.setUserID(1);
        REQUIRE(integrationTestUser.save());
    }
}

TEST_CASE("C7 Test Equality Operator")
{
    UserModel primary;
    UserModel other;

    primary.setUserID(22);
    primary.setLastName("AnyLastName");
    primary.setFirstName("AnyFirstName");
    primary.setMiddleInitial("A");
    primary.setEmail("AnyEmail@AnyDomain.dom");
    primary.setPassword("AnyPassword");
    primary.setLoginName("AnyLoginName");
    primary.setLastModifiedBy(1);
    primary.setLastLogin(common::TestTimeStampValue);
    primary.setCreatedTimeStamp(common::TestTimeStampValue);
    primary.setLastModifiedTimeStamp(common::TestTimeStampValue);

    other = primary;
    bool equality_test = primary == other;
    REQUIRE(equality_test);

    other.setUserID(1);
    equality_test = primary == other;
    REQUIRE_FALSE(equality_test);
}

TEST_CASE("C9 Test second constructor, the data base side constructor")
{
    UserDbQueryValues existingDataBaseDat;
    existingDataBaseDat.user_id = 23;
    existingDataBaseDat.id_organization = 3;
    existingDataBaseDat.last_name = "User";
    existingDataBaseDat.first_name = "Existing";
    existingDataBaseDat.middle_initial = "any";
    existingDataBaseDat.email_address = "AnyValidEmail@anyValidDomain.com";
    existingDataBaseDat.user_login = "ExistingUserany";
    existingDataBaseDat.hashed_password = "Why5mE3@mHm";
    existingDataBaseDat.created_timestamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_modified_time_stamp = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.last_login = common::toBoostDateTime(common::TestTimeStampValue);
    existingDataBaseDat.preferences = "8:30 AM;5:00 PM;1;1;1;0";
    existingDataBaseDat.deleted = 0;
    existingDataBaseDat.last_modified_by_user = 1;

    UserModel_shp integrationTestexistingData = std::make_shared<UserModel>(existingDataBaseDat);
    REQUIRE(integrationTestexistingData != nullptr);
    REQUIRE_EQ(integrationTestexistingData->getUserID(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(integrationTestexistingData->getOrganizationID(), static_cast<std::size_t>(existingDataBaseDat.id_organization.value()));
    REQUIRE_EQ(integrationTestexistingData->getLastName(), existingDataBaseDat.last_name);
    REQUIRE_EQ(integrationTestexistingData->getFirstName(), existingDataBaseDat.first_name);
    REQUIRE_EQ(integrationTestexistingData->getMiddleInitial(), existingDataBaseDat.middle_initial);
    REQUIRE_EQ(integrationTestexistingData->getEmail(), existingDataBaseDat.email_address);
    REQUIRE_EQ(integrationTestexistingData->getLoginName(), existingDataBaseDat.user_login);
    REQUIRE_EQ(integrationTestexistingData->getPassword(), existingDataBaseDat.hashed_password);
    REQUIRE_EQ(integrationTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
    REQUIRE_EQ(integrationTestexistingData->getStartTime(), "8:30 AM");
    REQUIRE_EQ(integrationTestexistingData->getEndTime(), "5:00 PM");
    REQUIRE(integrationTestexistingData->isPriorityInSchedule());
    REQUIRE(integrationTestexistingData->isMinorPriorityInSchedule());
    REQUIRE(integrationTestexistingData->isUsingLettersForMaorPriority());
    REQUIRE_FALSE(integrationTestexistingData->isSeparatingPriorityWithDot());
}
/*
 * This section is separate from the attribute testing because the preferences
 * are likely to be moved into their own table, but until that class exists
 * the code needs to be tested.
 */
TEST_CASE("C10 Test UserModel preference attributes access")
{
    integration_test_UserModel integrationTestUser;

    integrationTestUser.setLastName("AnyLastName");
    integrationTestUser.setFirstName("AnyFirstName");
    integrationTestUser.setMiddleInitial("A");
    integrationTestUser.setEmail("AnyEmail@AnyDomain.dom");
    integrationTestUser.setPassword("AnyPassword");
    integrationTestUser.setLoginName("AnyLoginName");
    integrationTestUser.setLastLogin(common::TestTimeStampValue);
    integrationTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    integrationTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);
    integrationTestUser.m_preferences.includeMinorPriorityInSchedule = false;
    integrationTestUser.m_preferences.includePriorityInSchedule = false;
    integrationTestUser.m_preferences.userLetterForMajorPriority = false;
    integrationTestUser.m_preferences.separateMajorAndMinorWithDot = false;

    SUBCASE("C8.1 Set preferred start schedule time")
    {
        std::string testValue("6:30 AM");
        integrationTestUser.setStartTime(testValue);
        REQUIRE_EQ(testValue, integrationTestUser.m_preferences.startTime);
        REQUIRE_EQ(testValue, integrationTestUser.getStartTime());
        REQUIRE(integrationTestUser.insert());
    }

    SUBCASE("C8.2 Set preferred end schedule time")
    {
        std::string testValue("4:30 PM");
        integrationTestUser.setEndTime(testValue);
        REQUIRE_EQ(testValue, integrationTestUser.m_preferences.endTime);
        REQUIRE_EQ(testValue, integrationTestUser.getEndTime());
        REQUIRE(integrationTestUser.insert());
    }

    SUBCASE("C8.3 Enable priority in schedule use")
    {
        bool testValue = true;;
        integrationTestUser.setPriorityInSchedule(testValue);
        REQUIRE_EQ(testValue, integrationTestUser.m_preferences.includePriorityInSchedule);
        REQUIRE_EQ(testValue, integrationTestUser.isPriorityInSchedule());
        REQUIRE(integrationTestUser.insert());
    }

    SUBCASE("C8.4 Enable minor priority in schedule use")
    {
        bool testValue = true;;
        integrationTestUser.setMinorPriorityInSchedule(testValue);
        REQUIRE_EQ(testValue, integrationTestUser.m_preferences.includeMinorPriorityInSchedule);
        REQUIRE_EQ(testValue, integrationTestUser.isMinorPriorityInSchedule());
        REQUIRE(integrationTestUser.insert());
    }

    SUBCASE("C8.5 Separate priority from minor priority with a dot in schedule use")
    {
        bool testValue = true;;
        integrationTestUser.setSeparatingPriorityWithDot(testValue);
        REQUIRE_EQ(testValue, integrationTestUser.m_preferences.separateMajorAndMinorWithDot);
        REQUIRE_EQ(testValue, integrationTestUser.isSeparatingPriorityWithDot());
        REQUIRE(integrationTestUser.insert());
    }

    SUBCASE("C8.6 Use a character in the alphabet for the major priority in schedule use")
    {
        bool testValue = true;;
        integrationTestUser.setUsingLettersForMaorPriority(testValue);
        REQUIRE_EQ(testValue, integrationTestUser.m_preferences.userLetterForMajorPriority);
        REQUIRE_EQ(testValue, integrationTestUser.isUsingLettersForMaorPriority());
        REQUIRE(integrationTestUser.insert());
    }

    SUBCASE("C8.7 Combine all the preferences into 1 insert")
    {
        std::string startTime("8:00 AM");
        std::string endTime("5:00 PM");
        bool allEnables = true;

        integrationTestUser.setStartTime(startTime);
        REQUIRE_EQ(startTime, integrationTestUser.m_preferences.startTime);

        integrationTestUser.setEndTime(endTime);
        REQUIRE_EQ(endTime, integrationTestUser.m_preferences.endTime);

        integrationTestUser.setPriorityInSchedule(allEnables);
        REQUIRE_EQ(allEnables, integrationTestUser.m_preferences.includePriorityInSchedule);

        integrationTestUser.setUsingLettersForMaorPriority(allEnables);
        REQUIRE_EQ(allEnables, integrationTestUser.m_preferences.userLetterForMajorPriority);

        integrationTestUser.setMinorPriorityInSchedule(allEnables);
        REQUIRE_EQ(allEnables, integrationTestUser.m_preferences.includeMinorPriorityInSchedule);

        integrationTestUser.setSeparatingPriorityWithDot(allEnables);
        REQUIRE_EQ(allEnables, integrationTestUser.m_preferences.separateMajorAndMinorWithDot);

        REQUIRE(integrationTestUser.insert());
    }
}

#endif // INTEGRATION_TEST_USERMODEL_H_

