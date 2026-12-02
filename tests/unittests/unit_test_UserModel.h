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
        unitTestUser.m_showTimeStamps = true;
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

    SUBCASE("B2.4 Already in database")
    {
        unitTestUser.m_forceException = false;
        unitTestUser.m_primaryKey = 0;
        unitTestUser.setUserID(1);
        REQUIRE_FALSE(unitTestUser.insert());
        std::string expectedError = "already in Database, use Update!";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
        if (unitTestUser.m_verboseOutput)
        {
            std::cerr << unitTestUser.getAllErrorMessages() << std::endl;
        }
    }

    SUBCASE("B2.5 Not modified")
    {
        unitTestUser.m_forceException = false;
        unitTestUser.m_primaryKey = 0;
        unitTestUser.clearModified();
        REQUIRE_FALSE(unitTestUser.insert());
        std::string expectedError = " not modified!";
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

    SUBCASE("B3.3 Not modified")
    {
        unitTestUser.m_forceException = false;
        unitTestUser.clearModified();
        REQUIRE_FALSE(unitTestUser.update());
        std::string expectedError = " not modified!";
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

    SUBCASE("B3.3 Not in database")
    {
        unitTestUser.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestUser.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE("B5 Unit Test User Model automatic user name generation")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");
    unitTestUser.setLastModifiedBy(1);
    unitTestUser.setLastLogin(common::TestTimeStampValue);
    unitTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);

    std::string testValue(unitTestUser.getLastName());
    testValue += unitTestUser.getFirstName();
    testValue += unitTestUser.getMiddleInitial();

    SUBCASE("B5.1 Generate user name and password")
    {
        unitTestUser.autoGenerateLoginAndPassword();
        REQUIRE_EQ(testValue, unitTestUser.getLoginName());
        REQUIRE_EQ(testValue, unitTestUser.getPassword());
        bool insertPassed = unitTestUser.insert();
        if (!insertPassed)
        {
            std::cerr << "unitTestUser.m_selfTest = " << (unitTestUser.m_selfTest? "TRUE": "FALSE") << std::endl;
            std::cerr << "Insert Failed " << unitTestUser.getAllErrorMessages() << std::endl;
        }
        CHECK_EQ(true, insertPassed);
    }

    SUBCASE("B5.2 Generate user name and password")
    {
        unitTestUser.setPassword("AnyPassword");
        unitTestUser.setLoginName("AnyLoginName");
        unitTestUser.autoGenerateLoginAndPassword();
        REQUIRE_EQ("AnyLoginName", unitTestUser.getLoginName());
        REQUIRE_EQ("AnyPassword", unitTestUser.getPassword());
        bool insertPassed = unitTestUser.insert();
        if (!insertPassed)
        {
            std::cerr << "unitTestUser.m_selfTest = " << (unitTestUser.m_selfTest? "TRUE": "FALSE") << std::endl;
            std::cerr << "Insert Failed " << unitTestUser.getAllErrorMessages() << std::endl;
        }
        REQUIRE_EQ(true, insertPassed);
    }
}

TEST_CASE("B6 Test UserModel save function")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");

    SUBCASE("B6.1 Missing Require values")
    {
        REQUIRE_FALSE(unitTestUser.save());
        std::string expectedError = "Missing User required ";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE("B6.2 Not Modified")
    {
        unitTestUser.clearModified();
        REQUIRE_FALSE(unitTestUser.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE("B6.3 should insert")
    {
        unitTestUser.autoGenerateLoginAndPassword();
        REQUIRE(unitTestUser.save());
    }

    SUBCASE("B6.4 should update")
    {
        unitTestUser.autoGenerateLoginAndPassword();
        unitTestUser.setUserID(1);
        REQUIRE(unitTestUser.save());
    }
}

TEST_CASE("B7 Test Equality Operator")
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

/*
 * This section is separate from the attribute testing because the preferences
 * are likely to be moved into their own table, but until that class exists
 * the code needs to be tested.
 */
TEST_CASE("B8 Test UserModel preference attributes access")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");
    unitTestUser.setPassword("AnyPassword");
    unitTestUser.setLoginName("AnyLoginName");
    unitTestUser.setLastLogin(common::TestTimeStampValue);
    unitTestUser.setCreatedTimeStamp(common::TestTimeStampValue);
    unitTestUser.setLastModifiedTimeStamp(common::TestTimeStampValue);
    unitTestUser.m_preferences.includeMinorPriorityInSchedule = false;
    unitTestUser.m_preferences.includePriorityInSchedule = false;
    unitTestUser.m_preferences.userLetterForMajorPriority = false;
    unitTestUser.m_preferences.separateMajorAndMinorWithDot = false;

    SUBCASE("B8.1 Set preferred start schedule time")
    {
        std::string testValue("6:30 AM");
        unitTestUser.setStartTime(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.startTime);
        REQUIRE_EQ(testValue, unitTestUser.getStartTime());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE("B8.2 Set preferred end schedule time")
    {
        std::string testValue("4:30 PM");
        unitTestUser.setEndTime(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.endTime);
        REQUIRE_EQ(testValue, unitTestUser.getEndTime());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE("B8.3 Enable priority in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setPriorityInSchedule(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.includePriorityInSchedule);
        REQUIRE_EQ(testValue, unitTestUser.isPriorityInSchedule());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE("B8.4 Enable minor priority in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setMinorPriorityInSchedule(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.includeMinorPriorityInSchedule);
        REQUIRE_EQ(testValue, unitTestUser.isMinorPriorityInSchedule());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE("B8.5 Separate priority from minor priority with a dot in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setSeparatingPriorityWithDot(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.separateMajorAndMinorWithDot);
        REQUIRE_EQ(testValue, unitTestUser.isSeparatingPriorityWithDot());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE("B8.6 Use a character in the alphabet for the major priority in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setUsingLettersForMaorPriority(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.userLetterForMajorPriority);
        REQUIRE_EQ(testValue, unitTestUser.isUsingLettersForMaorPriority());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE("B8.7 Combine all the preferences into 1 insert")
    {
        std::string startTime("8:00 AM");
        std::string endTime("5:00 PM");
        bool allEnables = true;

        unitTestUser.setStartTime(startTime);
        REQUIRE_EQ(startTime, unitTestUser.m_preferences.startTime);

        unitTestUser.setEndTime(endTime);
        REQUIRE_EQ(endTime, unitTestUser.m_preferences.endTime);

        unitTestUser.setPriorityInSchedule(allEnables);
        REQUIRE_EQ(allEnables, unitTestUser.m_preferences.includePriorityInSchedule);

        unitTestUser.setUsingLettersForMaorPriority(allEnables);
        REQUIRE_EQ(allEnables, unitTestUser.m_preferences.userLetterForMajorPriority);

        unitTestUser.setMinorPriorityInSchedule(allEnables);
        REQUIRE_EQ(allEnables, unitTestUser.m_preferences.includeMinorPriorityInSchedule);

        unitTestUser.setSeparatingPriorityWithDot(allEnables);
        REQUIRE_EQ(allEnables, unitTestUser.m_preferences.separateMajorAndMinorWithDot);

        REQUIRE(unitTestUser.insert());
    }
}

#endif // UNIT_TEST_USERMODEL_H_

