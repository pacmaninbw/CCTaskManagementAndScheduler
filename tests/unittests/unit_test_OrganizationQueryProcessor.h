#ifndef UNIT_TEST_ORGANIZATIONQUERYPROCESSOR_H_
#define UNIT_TEST_ORGANIZATIONQUERYPROCESSOR_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "OrganizationQueryProcessor.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

class unit_test_OrganizationQueries : public OrganizationQueryProcessor
{
public:
    unit_test_OrganizationQueries()
    {
        // By setting m_selfTest to true, the queries are not actually sent
        // to the database server, data retrieved will not be examined for
        // content, since it didn't come from the database.
        m_selfTest = true;
    }
    /*
     * Member variables from CoreDBInterface or QueryProcessor.h
     */
    using OrganizationQueryProcessor::m_dbConnection;
    using OrganizationQueryProcessor::m_errorMessages;
    using OrganizationQueryProcessor::m_forceError;
    using OrganizationQueryProcessor::m_forceException;
    using OrganizationQueryProcessor::m_formatOpts;
    using OrganizationQueryProcessor::m_listTypeName;
    using OrganizationQueryProcessor::m_QPmodelName;
    using OrganizationQueryProcessor::m_selfTest;
    using OrganizationQueryProcessor::m_showTimeStamps;
    using OrganizationQueryProcessor::m_stringOnlyResults;
    using OrganizationQueryProcessor::m_verboseOutput;
};

TEST_CASE(UNIT_TEST_ID_ORGQUERY"1 Unit Test OrganizationQueryProcessor Exception Handling")
{
    unit_test_OrganizationQueries orgQueryTests;
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineExecuteSqlQuery";

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.1 Test get all organizations for exception handling")
    {
        orgQueryTests.clearErrorMessages();
        // First check to see that it is successful
        OrganizationList testList = orgQueryTests.getAllOrganizations();
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        if (!shouldBeEmpty.empty())
        {
            std::cerr << "SUBCASE B1.1 Error Message:" << shouldBeEmpty << std::endl;
        }
        REQUIRE(shouldBeEmpty.empty());

        // Now check to see that it properly handles an exception
        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.getAllOrganizations();
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.2 Test get all active organizations for exception handling")
    {
        OrganizationList testList = orgQueryTests.getAllActiveOrganizations();
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.getAllActiveOrganizations();
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.3 Test get all deleted organizations for exception handling")
    {
        OrganizationList testList = orgQueryTests.getAllDeletedOrganizations();
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.getAllDeletedOrganizations();
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.4 Test get all find all organizations with the name specified for exception handling")
    {
        std::string testOrgname("Any organization name up to 255 characters, Inc.");

        OrganizationList testList = orgQueryTests.findOrganizationsByName(testOrgname);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.findOrganizationsByName(testOrgname);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.5 Test get all organizations where the primary user contact has the user ID for exception handling")
    {
        std::size_t primaryContactUserId = 23;

        OrganizationList testList = orgQueryTests.findOrganizationsByPrimaryContactID(primaryContactUserId);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.findOrganizationsByPrimaryContactID(primaryContactUserId);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    // We can only exercise failuer paths in unit testing for this query,
    // The query is a 2 step process that first finds the user by their
    // full name and then uses the user id from that query to search for
    // the organizations. This will require integration testing for full
    // coverage.
    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.6 Test get all organizations where the primary user contact has the the full user name exception handling")
    {
        std::string userLastName("User");
        std::string userFirstName("One");
        std::string userMiddleInit("P");
        std::string localExpectedError("User not found!");

        OrganizationList expectEmptyList = orgQueryTests.findOrganizationsByPrimaryContactName(userFirstName, userLastName, userMiddleInit);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        REQUIRE(actualError == doctest::Contains(localExpectedError));

        orgQueryTests.m_forceException = true;
        expectEmptyList = orgQueryTests.findOrganizationsByPrimaryContactName(userFirstName, userLastName, userMiddleInit);
        REQUIRE(expectEmptyList.empty());
        actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(localExpectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.7 Test get all organizations added in a date range for exception handling")
    {
        std::chrono::year_month_day startDate = common::TestDateRangeStartValue;
        std::chrono::year_month_day endDate = common::TestDateRangeEndValue;

        OrganizationList testList = orgQueryTests.getAllOrganizationsAddedBetween(startDate, endDate);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.getAllOrganizationsAddedBetween(startDate, endDate);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.8 Test get all organizations added on a specific date for exception handling")
    {
        std::chrono::year_month_day testDate = common::TestDateValue;

        OrganizationList testList = orgQueryTests.getAnyOrganizationsAddedOnDate(testDate);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.getAnyOrganizationsAddedOnDate(testDate);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.9 Test get all organizations modified on a specific date for exception handling")
    {
        std::chrono::year_month_day testDate = common::TestDateValue;

        OrganizationList testList = orgQueryTests.getAnyOrganizationsModifiedOnDate(testDate);
        REQUIRE_FALSE(testList.empty());
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationList expectEmptyList = orgQueryTests.getAnyOrganizationsModifiedOnDate(testDate);
        REQUIRE(expectEmptyList.empty());
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }

    SUBCASE(UNIT_TEST_ID_ORGQUERY"1.10 Test get the organizations by organization ID for exception handling")
    {
        std::size_t testId = 70;

        OrganizationModel_shp testOrg = orgQueryTests.getOrganizationById(testId);
        REQUIRE_FALSE(testOrg == nullptr);
        std::string shouldBeEmpty = orgQueryTests.getAllErrorMessages();
        REQUIRE(shouldBeEmpty.empty());

        orgQueryTests.m_forceException = true;
        OrganizationModel_shp excpectNull = orgQueryTests.getOrganizationById(testId);
        REQUIRE(excpectNull == nullptr);
        std::string actualError = orgQueryTests.getAllErrorMessages();
        if (actualError != expectedError)
        {
            std::cerr << "Actual Error Message: " << actualError << std::endl;
        }
        REQUIRE(actualError == doctest::Contains(expectedError));
    }
}

#endif // UNIT_TEST_ORGANIZATIONQUERYPROCESSOR_H_

