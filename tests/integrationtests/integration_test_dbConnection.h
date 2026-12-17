#ifndef INTEGRATION_TEST_DBCONNNECTION_H_
#define INTEGRATION_TEST_DBCONNNECTION_H_

// Project Header Files
#include "chronoBoostConversions.h"
#include "commonTestValues.h"
#include "TestDBConnection.h"
#include "UserModel.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files

TEST_CASE(INTEGRATION_TEST_ID_DBCONNECTION "1.1 Force exception test database connection")
{
    TestDBConnection integration_test_dbConnection;

    REQUIRE_FALSE(integration_test_dbConnection.isSelfTest());
    REQUIRE_FALSE(integration_test_dbConnection.isConnectingToProductionDB());
    REQUIRE_FALSE(integration_test_dbConnection.hasFormatOptions());
    REQUIRE_FALSE(integration_test_dbConnection.isForcingErrors());
    REQUIRE_FALSE(integration_test_dbConnection.isForcingExcpetions());

    integration_test_dbConnection.setForceException();
    REQUIRE(integration_test_dbConnection.isForcingExcpetions());

    REQUIRE_FALSE(integration_test_dbConnection.runTestConnect());
    std::string expectedError = "Forcing Exception in CoreDBInterface::coRoutineGetFormatOptions";
    std::string actualError = integration_test_dbConnection.getAllErrorMessages();
    std::cerr << actualError << std::endl;
    REQUIRE(actualError == doctest::Contains(expectedError));

    REQUIRE_FALSE(integration_test_dbConnection.isSelfTest());
    REQUIRE_FALSE(integration_test_dbConnection.isConnectingToProductionDB());
    REQUIRE_FALSE(integration_test_dbConnection.hasFormatOptions());
}

TEST_CASE(INTEGRATION_TEST_ID_DBCONNECTION "1.2 Integration test database connection")
{
    TestDBConnection integration_test_dbConnection;

    REQUIRE_FALSE(integration_test_dbConnection.isSelfTest());
    REQUIRE_FALSE(integration_test_dbConnection.isConnectingToProductionDB());
    REQUIRE_FALSE(integration_test_dbConnection.hasFormatOptions());
    REQUIRE_FALSE(integration_test_dbConnection.isForcingErrors());
    REQUIRE_FALSE(integration_test_dbConnection.isForcingExcpetions());

    REQUIRE(integration_test_dbConnection.runTestConnect());

    REQUIRE_FALSE(integration_test_dbConnection.isSelfTest());
    REQUIRE_FALSE(integration_test_dbConnection.isConnectingToProductionDB());
    REQUIRE(integration_test_dbConnection.hasFormatOptions());
}

TEST_CASE(INTEGRATION_TEST_ID_DBCONNECTION "1.3 Integration test production database connection")
{
    TestDBConnection integration_test_dbConnection;

    REQUIRE_FALSE(integration_test_dbConnection.isSelfTest());
    REQUIRE_FALSE(integration_test_dbConnection.isConnectingToProductionDB());
    REQUIRE_FALSE(integration_test_dbConnection.hasFormatOptions());
    REQUIRE_FALSE(integration_test_dbConnection.isForcingErrors());
    REQUIRE_FALSE(integration_test_dbConnection.isForcingExcpetions());

    integration_test_dbConnection.testAllConnections();
    REQUIRE(integration_test_dbConnection.runTestConnect());

    REQUIRE_FALSE(integration_test_dbConnection.isSelfTest());
    REQUIRE(integration_test_dbConnection.isConnectingToProductionDB());
    REQUIRE(integration_test_dbConnection.hasFormatOptions());

    // Force it to test detabase for all following tests.
    programOptions.mySqlDBName = "test_ptsdb";
}

#endif // INTEGRATION_TEST_DBCONNNECTION_H_
