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

TEST_CASE(INTEGRATION_TEST_ID_DBCONNECTION"1.1")
{
    TestDBConnection integration_test_dbConnection;

    integration_test_dbConnection.debugShowVariables("Integration test database connection");

    REQUIRE(integration_test_dbConnection.runTestConnect());

    integration_test_dbConnection.debugShowVariables("Integration test database connection");
}

#endif // INTEGRATION_TEST_DBCONNNECTION_H_


