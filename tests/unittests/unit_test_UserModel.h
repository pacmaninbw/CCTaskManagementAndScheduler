#ifndef UNIT_TEST_USERMODEL_H_
#define UNIT_TEST_USERMODEL_H_

// Project Header Files
#include "UserModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

// Test fixture to expose protected variables to unit testing.
class unit_test_UserModel : public UserModel
{
public:
    unit_test_UserModel()
    {
        // Since this is unit testing, set m_selfTest to true, this prevents
        // the generated code from being executed and stored in the database.
        m_selfTest = true;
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

TEST_CASE("B1 Unit Test UserModel attribute access")
{
    unit_test_UserModel unitTestUser;

    SUBCASE("B1.1 User ID access")
    {
        REQUIRE_EQ(unitTestUser.m_selfTest, true);

        std::size_t testValue = 1;
        unitTestUser.setUserID(testValue);
        REQUIRE_EQ(unitTestUser.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestUser.getUserID(), testValue);
    }

    SUBCASE("B1.2 Last Name Access")
    {
        std::string testValue("AnyLastName");
        unitTestUser.setLastName(testValue);
        REQUIRE_EQ(unitTestUser.m_lastName, testValue);
        REQUIRE_EQ(unitTestUser.getLastName(), testValue);
    }

    SUBCASE("B1.3 First Name Access")
    {
        std::string testValue("AnyFirstName");
        unitTestUser.setFirstName(testValue);
        REQUIRE_EQ(unitTestUser.m_firstName, testValue);
        REQUIRE_EQ(unitTestUser.getFirstName(), testValue);
    }

    SUBCASE("B1.4 Login Name Access")
    {
        std::string testValue("AnyLoginName");
        unitTestUser.setLoginName(testValue);
        REQUIRE_EQ(unitTestUser.m_loginName, testValue);
        REQUIRE_EQ(unitTestUser.getLoginName(), testValue);
    }

    SUBCASE("B1.5 Password Access")
    {
        std::string testValue("AnyPassword");
        unitTestUser.setPassword(testValue);
        REQUIRE_EQ(unitTestUser.m_password, testValue);
        REQUIRE_EQ(unitTestUser.getPassword(), testValue);
    }

    SUBCASE("B1.6 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestUser.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestUser.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestUser.getCreatedTSValue(), testValue);
    }

    SUBCASE("B1.7 Last Login Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestUser.setLastLogin(testValue);
        REQUIRE_EQ(unitTestUser.m_lastLogin.value(), testValue);
        REQUIRE_EQ(unitTestUser.getLastLogin(), testValue);
    }

    SUBCASE("B1.8 Email Access")
    {
        std::string testValue("AnyEmail");
        unitTestUser.setEmail(testValue);
        REQUIRE_EQ(unitTestUser.m_email, testValue);
        REQUIRE_EQ(unitTestUser.getEmail(), testValue);
    }

    SUBCASE("B1.9 Organization ID Access")
    {
        std::size_t testValue = 22;
        unitTestUser.setOrganizationID(testValue);
        REQUIRE_EQ(unitTestUser.m_organizationId, testValue);
        REQUIRE_EQ(unitTestUser.getOrganizationID(), testValue);
    }

    SUBCASE("B1.10 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestUser.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestUser.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestUser.getLastModifiedValue(), testValue);
    }

    SUBCASE("B1.11 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestUser.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestUser.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestUser.getLastModifiedBy(), testValue);
    }

    SUBCASE("B1.12 Get Model Name")
    {
        REQUIRE_EQ(unitTestUser.getModelName(), "User");
    }
}

TEST_CASE("B2 Test UserModel Insert")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");
    unitTestUser.setPassword("AnyPassword");
    unitTestUser.setLoginName("AnyLoginName");
    unitTestUser.setLastModifiedBy(1);
    unitTestUser.setLastLogin(common::TestTimeStampValue);
    unitTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE("B2.1 Successful insertion")
    {
        REQUIRE_EQ(unitTestUser.insert(), true);
    }

    if (unitTestUser.m_verboseOutput)
    {
        std::cout << unitTestUser << std::endl;
    }

    SUBCASE("B2.2 Force Exception")
    {
        unitTestUser.m_forceException = true;
        // Since the previous test was successful, the object primary key was set
        // which would prevent the insert from executing. This test is to see if
        // the code handles the exception properly.
        unitTestUser.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestUser.insert());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestUser.m_verboseOutput)
        {
            std::cerr << unitTestUser.getAllErrorMessages() << std::endl;
        }
    }

    // Remove a required value and make sure the insert fails.
    SUBCASE("B2.3 Missing Require Value")
    {
        unitTestUser.m_forceException = false;
        unitTestUser.m_primaryKey = 0;
        unitTestUser.m_lastName.clear();
        REQUIRE_FALSE(unitTestUser.insert());
        std::string expectedError = "Missing User required Last Name!";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestUser.m_verboseOutput)
        {
            std::cerr << unitTestUser.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE("B3 Unit Test UserModel update")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setUserID(1);
    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");
    unitTestUser.setPassword("AnyPassword");
    unitTestUser.setLoginName("AnyLoginName");
    unitTestUser.setLastModifiedBy(1);
    unitTestUser.setLastLogin(common::TestTimeStampValue);
    unitTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE("B3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestUser.update(), true);
    }

    SUBCASE("B3.2 Force Exception")
    {
        unitTestUser.m_forceException = true;
        REQUIRE_FALSE(unitTestUser.update());
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestUser.m_verboseOutput)
        {
            std::cerr << unitTestUser.getAllErrorMessages() << std::endl;
        }
    }
}

TEST_CASE("B4 Unit Test UserModel delete")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setUserID(1);
    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");
    unitTestUser.setPassword("AnyPassword");
    unitTestUser.setLoginName("AnyLoginName");
    unitTestUser.setLastModifiedBy(1);
    unitTestUser.setLastLogin(common::TestTimeStampValue);
    unitTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    SUBCASE("B4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestUser.hide(1), true);
    }

    SUBCASE("B3.2 Force Exception")
    {
        unitTestUser.m_forceException = true;
        REQUIRE_FALSE(unitTestUser.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_USERMODEL_H_

