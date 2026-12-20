#ifndef INTEGRATION_TEST_USERMODEL_H_
#define INTEGRATION_TEST_USERMODEL_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "commonUtilities.h"
#include "UserModel.h"
#include "UserQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <ranges>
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

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "2 Integration test UserModel add 2 more users for future tests")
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

 TEST_CASE(INTEGRATION_TEST_ID_USERMODEL "3 Integration test UserModel Queries")
 {
    UserQueryProcessor userFinder;

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "3.1 Get user by full name then test all other get user methods")
    {
        bool usersAreEquivalent = false;

        // 511 is an arbitrary number much higher than the number of users in the test database
        UserModel_shp testControl = userFinder.getUserByID(511);
        REQUIRE_FALSE(userFinder.getAllErrorMessages().empty());
        REQUIRE(userFinder.getAllErrorMessages() == doctest::Contains("User not found!"));
        REQUIRE(testControl == nullptr);

        testControl = userFinder.getUserByFullName("Case", "Space", "O");
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE(testControl != nullptr);

        // Ensure euqivalence test is working.
        UserModel_shp testControl2 = userFinder.getUserByID(1);
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE(testControl2 != nullptr);
        usersAreEquivalent = *testControl == *testControl2;
        REQUIRE_FALSE(usersAreEquivalent);

        UserModel_shp testByUserID = userFinder.getUserByID(testControl->getUserID());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE(testByUserID != nullptr);
        usersAreEquivalent = *testControl == *testByUserID;
        REQUIRE(usersAreEquivalent);

        UserModel_shp testByEMail = userFinder.getUserByEmail(testControl->getEmail());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE(testByEMail != nullptr);
        usersAreEquivalent = *testControl == *testByEMail;
        REQUIRE(usersAreEquivalent);

        UserModel_shp testByLoginAndPassword = userFinder.getUserByLoginAndPassword(testControl->getLoginName(), testControl->getPassword());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE(testByLoginAndPassword != nullptr);
        usersAreEquivalent = *testControl == *testByLoginAndPassword;
        REQUIRE(usersAreEquivalent);

        UserModel_shp testByLogin = userFinder.getUserByLoginName(testControl->getLoginName());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE(testByLogin != nullptr);
        usersAreEquivalent = *testControl == *testByLogin;
        REQUIRE(usersAreEquivalent);
    }
 
    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "3.2 Get all users")
    {
        UserModelList allUsers = userFinder.getAllUsers();
        REQUIRE_FALSE(allUsers.empty());
        REQUIRE(userFinder.getAllErrorMessages().empty());
    }

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "3.3 Get all active users delete one user then compare results of second get all active users")
    {
        UserModelList testControlList = userFinder.getAllActiveUsers();
        REQUIRE_FALSE(testControlList.empty());
        REQUIRE(userFinder.getAllErrorMessages().empty());

        UserModelList deletedUsers;
        std::size_t itemsToDelete = 1;

        if (testControlList.size() > 4)
        {
            itemsToDelete = 2;
        }

        std::size_t index = testControlList.size() - itemsToDelete;

        for (auto& todelete : testControlList | std::views::drop(index))
        {
            todelete->setLastModifiedBy(1);
            todelete->hide(0);
            REQUIRE(todelete->getAllErrorMessages().empty());
            REQUIRE(todelete->isDeleted());
            deletedUsers.push_back(todelete);
        }

        UserModelList afterDelete = userFinder.getAllActiveUsers();
        REQUIRE_FALSE(afterDelete.empty());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE_EQ(afterDelete.size(), testControlList.size() - itemsToDelete);

        UserModelList todaysDeletedUsers = userFinder.getAllUsersDeletedOn(common::getTodaysDate());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE_FALSE(todaysDeletedUsers.empty());

        for (auto& wasDeleted: deletedUsers)
        {
            auto foundDeletedUser = [&](UserModel_shp item)
            { return item->getUserID() == wasDeleted->getUserID(); };

            REQUIRE(std::find_if(afterDelete.begin(), afterDelete.end(), foundDeletedUser) == afterDelete.end());
            REQUIRE_FALSE(std::find_if(todaysDeletedUsers.begin(), todaysDeletedUsers.end(), foundDeletedUser) == todaysDeletedUsers.end());
        }
    }

    SUBCASE(INTEGRATION_TEST_ID_USERMODEL "3.4 Test get all users added on a specific date.")
    {
        UserModelList allUsers = userFinder.getAllUsers();
        REQUIRE_FALSE(allUsers.empty());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE_GT(allUsers.size(), static_cast<std::size_t>(1));

        UserModelList allUsersAddedToday = userFinder.getAllUsersAddedOn(common::getTodaysDate());
        REQUIRE_FALSE(allUsersAddedToday.empty());
        REQUIRE(userFinder.getAllErrorMessages().empty());
        REQUIRE_EQ(allUsersAddedToday.size(), allUsers.size());

        for (auto& user: allUsers)
        {
            auto foundUser = [&](UserModel_shp item) { return item->getUserID() == user->getUserID(); };

            REQUIRE_FALSE(std::find_if(allUsersAddedToday.begin(), allUsersAddedToday.end(), foundUser) == allUsersAddedToday.end());
        }

        UserModelList allUsersAdded2DaysAgo = userFinder.getAllUsersAddedOn(common::getTodaysDateMinus(2));
        REQUIRE(allUsersAdded2DaysAgo.empty());
        REQUIRE(userFinder.getAllErrorMessages().empty());
    }
}

#endif // INTEGRATION_TEST_USERMODEL_H_
