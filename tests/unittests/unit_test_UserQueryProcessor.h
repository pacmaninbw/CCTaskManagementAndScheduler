#ifndef UNIT_TEST_USERQUERYPROCESSOR_H_
#define UNIT_TEST_USERQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "OrganizationModel.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_UserQueryProcessor : public UserQueryProcessor
{
public:
    unit_test_UserQueryProcessor()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using UserQueryProcessor::m_dbConnection;
    using UserQueryProcessor::m_errorMessages;
    using UserQueryProcessor::m_forceError;
    using UserQueryProcessor::m_forceException;
    using UserQueryProcessor::m_formatOpts;
    using UserQueryProcessor::m_listTypeName;
    using UserQueryProcessor::m_QPmodelName;
    using UserQueryProcessor::m_selfTest;
    using UserQueryProcessor::m_showTimeStamps;
    using UserQueryProcessor::m_stringOnlyResults;
    using UserQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_USERQUERY"1 Unit Test UserQueryProcessor Exception Handling") {
    unit_test_UserQueryProcessor unitTestUserQueries;
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlQuery";

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.1 Test get all users for exception handling")
    {
        // First check to see that it is successful
        UserModelList testList = unitTestUserQueries.getAllUsers();
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        // Now check to see that it properly handles an exception
        unitTestUserQueries.m_forceException = true;
        UserModelList expectEmptyList = unitTestUserQueries.getAllUsers();
        REQUIRE(expectEmptyList.empty());
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.2 Test get user by User ID for exception handling")
    {
        UserModel_shp testUser = unitTestUserQueries.getUserByID(1);
        REQUIRE(testUser != nullptr);
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModel_shp expectNullPtr = unitTestUserQueries.getUserByID(1);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.3 Test get user by User Name for exception handling")
    {
        std::string testUser1("UserOne");
        UserModel_shp testUser = unitTestUserQueries.getUserByLoginName(testUser1);
        REQUIRE(testUser != nullptr);
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModel_shp expectNullPtr = unitTestUserQueries.getUserByLoginName(testUser1);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.4 Test get user by email address for exception handling")
    {
        std::string testUser1("UserOne@readyUserOne.com");
        UserModel_shp testUser = unitTestUserQueries.getUserByEmail(testUser1);
        REQUIRE(testUser != nullptr);
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModel_shp expectNullPtr = unitTestUserQueries.getUserByEmail(testUser1);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.5 Test get user by user login and password exception handling")
    {
        std::string testUser1("UserOne");
        std::string testPassword("testPassword");
        UserModel_shp testUser = unitTestUserQueries.getUserByLoginAndPassword(testUser1, testPassword);
        REQUIRE(testUser != nullptr);
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModel_shp expectNullPtr = unitTestUserQueries.getUserByLoginAndPassword(testUser1, testPassword);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.6 Test get user by user login and password exception handling")
    {
        std::string testFirstName("First");
        std::string testLastName("Last");
        std::string testMiddleI("middle");

        std::string testUser1("UserOne");
        std::string testPassword("testPassword");
        UserModel_shp testUser = unitTestUserQueries.getUserByFullName(testFirstName, testLastName, testMiddleI);
        REQUIRE(testUser != nullptr);
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModel_shp expectNullPtr = unitTestUserQueries.getUserByFullName(testFirstName, testLastName, testMiddleI);
        REQUIRE(expectNullPtr == nullptr);
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.7 Test get all users added on a specific date")
    {
        std::chrono::year_month_day testDate = common::ProductionTestDataAddedDate;
        UserModelList testList = unitTestUserQueries.getAllUsersAddedOn(testDate);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModelList expectEmptyList = unitTestUserQueries.getAllUsersAddedOn(testDate);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.8 Test get all users deleted on a specific date")
    {
        std::chrono::year_month_day testDate = common::ProductionTestDataAddedDate;
        UserModelList testList = unitTestUserQueries.getAllUsersDeletedOn(testDate);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModelList expectEmptyList = unitTestUserQueries.getAllUsersDeletedOn(testDate);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.9 Test get all active users")
    {
        UserModelList testList = unitTestUserQueries.getAllActiveUsers();
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModelList expectEmptyList = unitTestUserQueries.getAllActiveUsers();
        REQUIRE(expectEmptyList.empty());
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_USERQUERY"1.10 Test get all users from a specific organization")
    {
        OrganizationModel_shp testOrganization = std::make_shared<OrganizationModel>();

        UserModelList testList = unitTestUserQueries.getAllUsersFrom(testOrganization);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        unitTestUserQueries.m_forceException = true;
        UserModelList expectEmptyList = unitTestUserQueries.getAllUsersFrom(testOrganization);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = unitTestUserQueries.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_USERQUERYPROCESSOR_H_

