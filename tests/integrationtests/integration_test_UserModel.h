#ifndef INTEGRATION_TEST_USERMODEL_H_
#define INTEGRATION_TEST_USERMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "UserModel.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <string>
#include <vector>

// Test fixture to expose protected variables to integration testing.
class integration_test_UserModel : public UserModel
{
public:
// Member variables from CoreDBInterface or ModelDBInterface
    using UserModel::m_dbConnection;
    using UserModel::m_selfTest;
};

TEST_CASE(INTEGRATION_TEST_ID_USERMODEL"1 Integration User Model test sanity check")
{
    // Stop if testing the production database rather than the test database
    integration_test_UserModel integrationTestUser;

    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    REQUIRE_FALSE(integrationTestUser.m_selfTest);
    REQUIRE(integrationTestUser.m_dbConnection.username == environmentMySQLUser);
    REQUIRE(integrationTestUser.m_dbConnection.password == environmentMySQLPassword);
    REQUIRE(integrationTestUser.m_dbConnection.database == "test_ptsdb");
 }

 TEST_CASE(INTEGRATION_TEST_ID_USERMODEL"2 Integration test UserModel insert into database.")
 {
    UserQueryProcessor userFinder;

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "2.1 Integration test UserModel insert should fail, user was added in Organization test.")
    {
        UserModel_shp userOne = userFinder.getUserByFullName("One", "User", "P");
        REQUIRE(userOne != nullptr);

        UserModel alreadyInDB;
        alreadyInDB.setLastName(userOne->getLastName());
        alreadyInDB.setFirstName(userOne->getFirstName());
        alreadyInDB.setMiddleInitial(userOne->getMiddleInitial());
        alreadyInDB.setEmail(userOne->getEmail());
        alreadyInDB.autoGenerateLoginAndPassword();

        REQUIRE_FALSE(alreadyInDB.insert());

        std::string emsg = alreadyInDB.getAllErrorMessages();
        std::cerr << "Expected error message: " << emsg << std::endl;
        REQUIRE_FALSE(emsg.empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "2.1 Test missing required fields in UserModel insert")
    {
        UserModel insertionFailurePath;

        REQUIRE_FALSE(insertionFailurePath.insert());
        std::string expectedError = "Missing User required ";
        std::string actualErrorMessage = insertionFailurePath.getAllErrorMessages();

        REQUIRE(actualErrorMessage == doctest::Contains("User not modified!"));

        // Modify some fields that aren't required.
        insertionFailurePath.setCreatedTimeStamp(common::TestTimeStampValue);
        insertionFailurePath.setLastModifiedTimeStamp(common::TestTimeStampValue);
        insertionFailurePath.setLastModifiedBy(1);
        insertionFailurePath.setMiddleInitial("Q");

        REQUIRE_FALSE(insertionFailurePath.insert());
        actualErrorMessage = insertionFailurePath.getAllErrorMessages();
        REQUIRE(actualErrorMessage == doctest::Contains(expectedError));
        REQUIRE(actualErrorMessage == doctest::Contains("Last Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("First Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Email"));
        REQUIRE(actualErrorMessage == doctest::Contains("Login Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Password"));

        insertionFailurePath.setLastName("Public");
        REQUIRE_FALSE(insertionFailurePath.insert());
        actualErrorMessage = insertionFailurePath.getAllErrorMessages();
        REQUIRE(actualErrorMessage == doctest::Contains(expectedError));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Last Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("First Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Email"));
        REQUIRE(actualErrorMessage == doctest::Contains("Login Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Password"));

        insertionFailurePath.setFirstName("John");
        REQUIRE_FALSE(insertionFailurePath.insert());
        actualErrorMessage = insertionFailurePath.getAllErrorMessages();
        REQUIRE(actualErrorMessage == doctest::Contains(expectedError));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Last Name"));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("First Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Email"));
        REQUIRE(actualErrorMessage == doctest::Contains("Login Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Password"));

        insertionFailurePath.setEmail("anyone@gmail.com");
        REQUIRE_FALSE(insertionFailurePath.insert());
        actualErrorMessage = insertionFailurePath.getAllErrorMessages();
        REQUIRE(actualErrorMessage == doctest::Contains(expectedError));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Last Name"));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("First Name"));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Email"));
        REQUIRE(actualErrorMessage == doctest::Contains("Login Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Password"));

        insertionFailurePath.setLoginName("JohnQPublic");
        REQUIRE_FALSE(insertionFailurePath.insert());
        actualErrorMessage = insertionFailurePath.getAllErrorMessages();
        REQUIRE(actualErrorMessage == doctest::Contains(expectedError));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Last Name"));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("First Name"));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Email"));
        REQUIRE_FALSE(actualErrorMessage == doctest::Contains("Login Name"));
        REQUIRE(actualErrorMessage == doctest::Contains("Password"));

        insertionFailurePath.setPassword("JohnQPublic");
        REQUIRE(insertionFailurePath.insert());
        REQUIRE(insertionFailurePath.getAllErrorMessages().empty());

        UserModel_shp insertionCheck = userFinder.getUserByFullName(insertionFailurePath.getLastName(), 
            insertionFailurePath.getFirstName(), insertionFailurePath.getMiddleInitial());
        REQUIRE(insertionCheck != nullptr);

    }

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "2 Integration test UserModel add 2 more users for fuure tests")
    {
        UserModel testUserN;
        testUserN.setLastName("Doe");
        testUserN.setFirstName("Jane");
        testUserN.setMiddleInitial("R");
        testUserN.setEmail("jdr@gmail.com");
        testUserN.autoGenerateLoginAndPassword();
        testUserN.setCreatedTimeStamp(common::TestTimeStampValue);
        testUserN.setLastModifiedTimeStamp(common::TestTimeStampValue);
        testUserN.setLastModifiedBy(1);
        testUserN.setStartTime("5:00 AM");
        testUserN.setEndTime("3:00 PM");
        REQUIRE(testUserN.insert());

        UserModel_shp insertionCheck1 = userFinder.getUserByFullName(testUserN.getLastName(), testUserN.getFirstName(), testUserN.getMiddleInitial());
        REQUIRE(insertionCheck1 != nullptr);

        UserModel testUserNPlus1;
        testUserNPlus1.setLastName("Case");
        testUserNPlus1.setFirstName("Space");
        testUserNPlus1.setMiddleInitial("O");
        testUserNPlus1.setEmail("spacecase@gmail.com");
        testUserNPlus1.autoGenerateLoginAndPassword();
        testUserNPlus1.setCreatedTimeStamp(common::TestTimeStampValue);
        testUserNPlus1.setLastModifiedTimeStamp(common::TestTimeStampValue);
        testUserNPlus1.setLastModifiedBy(1);
        testUserNPlus1.setStartTime("6:00 AM");
        testUserNPlus1.setEndTime("4:00 PM");
        REQUIRE(testUserNPlus1.insert());

        UserModel_shp insertionCheck2 = userFinder.getUserByFullName(testUserNPlus1.getLastName(), testUserNPlus1.getFirstName(), testUserNPlus1.getMiddleInitial());
        REQUIRE(insertionCheck2 != nullptr);
    }
 }

 TEST_CASE(INTEGRATION_TEST_ID_USERMODEL "3 Integration test UserModel ")
 {
 }

 TEST_CASE(INTEGRATION_TEST_ID_USERMODEL "4 Integration test UserModel ")
 {
 }

 TEST_CASE(INTEGRATION_TEST_ID_USERMODEL "5 Integration test UserModel ")
 {
 }

#endif // INTEGRATION_TEST_USERMODEL_H_
