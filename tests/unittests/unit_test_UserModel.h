#ifndef UNIT_TEST_USERMODEL_H_
#define UNIT_TEST_USERMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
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
    using UserModel::m_unitTest;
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

TEST_CASE(UNIT_TEST_ID_USERMODEL"1 Unit Test UserModel attribute access")
{
    unit_test_UserModel unitTestUser;

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.1 User ID access")
    {
        REQUIRE_EQ(unitTestUser.m_unitTest, true);

        std::size_t testValue = 1;
        unitTestUser.setUserID(testValue);
        REQUIRE_EQ(unitTestUser.m_primaryKey, testValue);
        REQUIRE_EQ(unitTestUser.getUserID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.2 Last Name Access")
    {
        std::string testValue("AnyLastName");
        unitTestUser.setLastName(testValue);
        REQUIRE_EQ(unitTestUser.m_lastName, testValue);
        REQUIRE_EQ(unitTestUser.getLastName(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.3 First Name Access")
    {
        std::string testValue("AnyFirstName");
        unitTestUser.setFirstName(testValue);
        REQUIRE_EQ(unitTestUser.m_firstName, testValue);
        REQUIRE_EQ(unitTestUser.getFirstName(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.4 Login Name Access")
    {
        std::string testValue("AnyLoginName");
        unitTestUser.setLoginName(testValue);
        REQUIRE_EQ(unitTestUser.m_loginName, testValue);
        REQUIRE_EQ(unitTestUser.getLoginName(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.5 Password Access")
    {
        std::string testValue("AnyPassword");
        unitTestUser.setPassword(testValue);
        REQUIRE_EQ(unitTestUser.m_password, testValue);
        REQUIRE_EQ(unitTestUser.getPassword(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.6 Creation Date Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestUser.setCreatedTimeStamp(testValue);
        REQUIRE_EQ(unitTestUser.m_createdTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestUser.getCreatedTSValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.7 Last Login Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestUser.setLastLogin(testValue);
        REQUIRE_EQ(unitTestUser.m_lastLogin.value(), testValue);
        REQUIRE_EQ(unitTestUser.getLastLogin(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.8 Email Access")
    {
        std::string testValue("AnyEmail");
        unitTestUser.setEmail(testValue);
        REQUIRE_EQ(unitTestUser.m_email, testValue);
        REQUIRE_EQ(unitTestUser.getEmail(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.9 Organization ID Access")
    {
        std::size_t testValue = 22;
        unitTestUser.setOrganizationID(testValue);
        REQUIRE_EQ(unitTestUser.m_organizationId, testValue);
        REQUIRE_EQ(unitTestUser.getOrganizationID(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.10 Last Modified TimeStamp Access")
    {
        std::chrono::system_clock::time_point testValue = common::TestTimeStampValue;
        unitTestUser.setLastModifiedTimeStamp(testValue);
        REQUIRE_EQ(unitTestUser.m_lastUpdateTimeStamp.value(), testValue);
        REQUIRE_EQ(unitTestUser.getLastModifiedValue(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.11 Last Modified by User Access")
    {
        std::size_t testValue = 3;
        unitTestUser.setLastModifiedBy(testValue);
        REQUIRE_EQ(unitTestUser.m_lastModifiedByUser, testValue);
        REQUIRE_EQ(unitTestUser.getLastModifiedBy(), testValue);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"1.12 Get Model Name")
    {
        REQUIRE_EQ(unitTestUser.getModelName(), "User");
    }
}

TEST_CASE(UNIT_TEST_ID_USERMODEL"2 Test UserModel Insert")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"2.1 Successful insertion")
    {
        REQUIRE_EQ(unitTestUser.insert(), true);
    }

    if (unitTestUser.m_verboseOutput)
    {
        unitTestUser.m_showTimeStamps = true;
        std::cout << unitTestUser << std::endl;
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"2.2 Force Exception")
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
    SUBCASE(UNIT_TEST_ID_USERMODEL"2.3 Missing Require Value")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"2.4 Already in database")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"2.5 Not modified")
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

TEST_CASE(UNIT_TEST_ID_USERMODEL"3 Unit Test UserModel update")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"3.1 Successful modification")
    {
        REQUIRE_EQ(unitTestUser.update(), true);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"3.2 Force Exception")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"3.3 Not modified")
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

TEST_CASE(UNIT_TEST_ID_USERMODEL"4 Unit Test UserModel delete")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"4.1 Successful modification")
    {
        REQUIRE_EQ(unitTestUser.hide(1), true);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"4.2 Force Exception")
    {
        unitTestUser.m_forceException = true;
        REQUIRE_FALSE(unitTestUser.hide(1));
        std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"4.3 Not in database")
    {
        unitTestUser.m_primaryKey = 0;
        REQUIRE_FALSE(unitTestUser.hide(1));
        std::string expectedError = "not in Database, nothing to delete!";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }
}

TEST_CASE(UNIT_TEST_ID_USERMODEL"5 Unit Test User Model automatic user name generation")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"5.1 Generate user name and password")
    {
        unitTestUser.autoGenerateLoginAndPassword();
        REQUIRE_EQ(testValue, unitTestUser.getLoginName());
        REQUIRE_EQ(testValue, unitTestUser.getPassword());
        bool insertPassed = unitTestUser.insert();
        if (!insertPassed)
        {
            std::cerr << "unitTestUser.m_selfTest = " << (unitTestUser.m_unitTest? "TRUE": "FALSE") << std::endl;
            std::cerr << "Insert Failed " << unitTestUser.getAllErrorMessages() << std::endl;
        }
        CHECK_EQ(true, insertPassed);
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"5.2 Generate user name and password")
    {
        unitTestUser.setPassword("AnyPassword");
        unitTestUser.setLoginName("AnyLoginName");
        unitTestUser.autoGenerateLoginAndPassword();
        REQUIRE_EQ("AnyLoginName", unitTestUser.getLoginName());
        REQUIRE_EQ("AnyPassword", unitTestUser.getPassword());
        bool insertPassed = unitTestUser.insert();
        if (!insertPassed)
        {
            std::cerr << "unitTestUser.m_selfTest = " << (unitTestUser.m_unitTest? "TRUE": "FALSE") << std::endl;
            std::cerr << "Insert Failed " << unitTestUser.getAllErrorMessages() << std::endl;
        }
        REQUIRE_EQ(true, insertPassed);
    }
}

TEST_CASE(UNIT_TEST_ID_USERMODEL"6 Test UserModel save function")
{
    unit_test_UserModel unitTestUser;

    unitTestUser.setLastName("AnyLastName");
    unitTestUser.setFirstName("AnyFirstName");
    unitTestUser.setMiddleInitial("A");
    unitTestUser.setEmail("AnyEmail@AnyDomain.dom");

    SUBCASE(UNIT_TEST_ID_USERMODEL"6.1 Missing Require values")
    {
        REQUIRE_FALSE(unitTestUser.save());
        std::string expectedError = "Missing User required ";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"6.2 Not Modified")
    {
        unitTestUser.clearModified();
        REQUIRE_FALSE(unitTestUser.save());
        std::string expectedError = "not modified, no changes to save";
        REQUIRE(unitTestUser.getAllErrorMessages() == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"6.3 should insert")
    {
        unitTestUser.autoGenerateLoginAndPassword();
        REQUIRE(unitTestUser.save());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"6.4 should update")
    {
        unitTestUser.autoGenerateLoginAndPassword();
        unitTestUser.setUserID(1);
        REQUIRE(unitTestUser.save());
    }
}

TEST_CASE(UNIT_TEST_ID_USERMODEL"7 Test Equality Operator")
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

TEST_CASE(UNIT_TEST_ID_USERMODEL"9 Test second constructor, the data base side constructor")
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

    UserModel_shp unitTestexistingData = std::make_shared<UserModel>(existingDataBaseDat);
    REQUIRE(unitTestexistingData != nullptr);
    REQUIRE_EQ(unitTestexistingData->getUserID(), static_cast<std::size_t>(existingDataBaseDat.user_id));
    REQUIRE_EQ(unitTestexistingData->getOrganizationID(), static_cast<std::size_t>(existingDataBaseDat.id_organization.value()));
    REQUIRE_EQ(unitTestexistingData->getLastName(), existingDataBaseDat.last_name);
    REQUIRE_EQ(unitTestexistingData->getFirstName(), existingDataBaseDat.first_name);
    REQUIRE_EQ(unitTestexistingData->getMiddleInitial(), existingDataBaseDat.middle_initial);
    REQUIRE_EQ(unitTestexistingData->getEmail(), existingDataBaseDat.email_address);
    REQUIRE_EQ(unitTestexistingData->getLoginName(), existingDataBaseDat.user_login);
    REQUIRE_EQ(unitTestexistingData->getPassword(), existingDataBaseDat.hashed_password);
    REQUIRE_EQ(unitTestexistingData->getLastModifiedBy(), static_cast<std::size_t>(existingDataBaseDat.last_modified_by_user));
    REQUIRE_EQ(unitTestexistingData->getStartTime(), "8:30 AM");
    REQUIRE_EQ(unitTestexistingData->getEndTime(), "5:00 PM");
    REQUIRE(unitTestexistingData->isPriorityInSchedule());
    REQUIRE(unitTestexistingData->isMinorPriorityInSchedule());
    REQUIRE(unitTestexistingData->isUsingLettersForMaorPriority());
    REQUIRE_FALSE(unitTestexistingData->isSeparatingPriorityWithDot());
}
/*
 * This section is separate from the attribute testing because the preferences
 * are likely to be moved into their own table, but until that class exists
 * the code needs to be tested.
 */
TEST_CASE(UNIT_TEST_ID_USERMODEL"10 Test UserModel preference attributes access")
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

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.1 Set preferred start schedule time")
    {
        std::string testValue("6:30 AM");
        unitTestUser.setStartTime(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.startTime);
        REQUIRE_EQ(testValue, unitTestUser.getStartTime());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.2 Set preferred end schedule time")
    {
        std::string testValue("4:30 PM");
        unitTestUser.setEndTime(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.endTime);
        REQUIRE_EQ(testValue, unitTestUser.getEndTime());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.3 Enable priority in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setPriorityInSchedule(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.includePriorityInSchedule);
        REQUIRE_EQ(testValue, unitTestUser.isPriorityInSchedule());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.4 Enable minor priority in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setMinorPriorityInSchedule(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.includeMinorPriorityInSchedule);
        REQUIRE_EQ(testValue, unitTestUser.isMinorPriorityInSchedule());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.5 Separate priority from minor priority with a dot in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setSeparatingPriorityWithDot(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.separateMajorAndMinorWithDot);
        REQUIRE_EQ(testValue, unitTestUser.isSeparatingPriorityWithDot());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.6 Use a character in the alphabet for the major priority in schedule use")
    {
        bool testValue = true;;
        unitTestUser.setUsingLettersForMaorPriority(testValue);
        REQUIRE_EQ(testValue, unitTestUser.m_preferences.userLetterForMajorPriority);
        REQUIRE_EQ(testValue, unitTestUser.isUsingLettersForMaorPriority());
        REQUIRE(unitTestUser.insert());
    }

    SUBCASE(UNIT_TEST_ID_USERMODEL"8.7 Combine all the preferences into 1 insert")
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

