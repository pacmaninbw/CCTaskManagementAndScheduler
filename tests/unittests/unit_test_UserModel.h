#ifndef UNIT_TEST_USERMODEL_H_
#define UNIT_TEST_USERMODEL_H_

// Project Header Files
#include "UserModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_UserModel : public UserModel
{
public:
    unit_test_UserModel()
    {
        m_selfTest = true;
    }
    using UserModel::m_primaryKey;
    using UserModel::m_lastName;
    using UserModel::m_firstName;
    using UserModel::m_middleInitial;
    using UserModel::m_email;
    using UserModel::m_loginName;
    using UserModel::m_password;
    using UserModel::m_preferences;
    using UserModel::m_lastLogin;
    using UserModel::m_organizationId;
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

};

TEST_CASE("Unit Test UserModel User ID access") {
    unit_test_UserModel unitTestUser;

    REQUIRE_EQ(unitTestUser.m_selfTest, true);

    std::size_t testValue = 1;
    unitTestUser.setUserID(testValue);
    REQUIRE_EQ(unitTestUser.m_primaryKey, testValue);
    REQUIRE_EQ(unitTestUser.getUserID(), testValue);
}

TEST_CASE("Unit Test UserModel Last Name Access") {
    unit_test_UserModel unitTestUser;

    CHECK(unitTestUser.m_selfTest == true);

    std::string testValue("AnyLastName");
    unitTestUser.setLastName(testValue);
    REQUIRE_EQ(unitTestUser.m_lastName, testValue);
    REQUIRE_EQ(unitTestUser.getLastName(), testValue);
}

TEST_CASE("Unit Test UserModel First Name Access") {
    unit_test_UserModel unitTestUser;

    CHECK(unitTestUser.m_selfTest == true);

    std::string testValue("AnyFirstName");
    unitTestUser.setFirstName(testValue);
    REQUIRE_EQ(unitTestUser.m_firstName, testValue);
    REQUIRE_EQ(unitTestUser.getFirstName(), testValue);
}

TEST_CASE("Unit Test UserModel Login Name Access") {
    unit_test_UserModel unitTestUser;

    std::string testValue("AnyLoginName");
    unitTestUser.setLoginName(testValue);
    REQUIRE_EQ(unitTestUser.m_loginName, testValue);
    REQUIRE_EQ(unitTestUser.getLoginName(), testValue);
}

TEST_CASE("Unit Test UserModel Password Access") {
    unit_test_UserModel unitTestUser;

    std::string testValue("AnyPassword");
    unitTestUser.setPassword(testValue);
    REQUIRE_EQ(unitTestUser.m_password, testValue);
    REQUIRE_EQ(unitTestUser.getPassword(), testValue);
}

TEST_CASE("Unit Test UserModel Creation Date Access") {
    unit_test_UserModel unitTestUser;

    std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
    unitTestUser.setCreatedTimeStamp(testValue);
    REQUIRE_EQ(unitTestUser.m_createdTimeStamp.value(), testValue);
    REQUIRE_EQ(unitTestUser.getCreatedTSValue(), testValue);
}

#endif // UNIT_TEST_USERMODEL_H_

