/*
 * Perform integration tests on the database models and the database queries.
 *
 * While unit testing provides over 95% test coverage by itself, it does not
 * and can not test the generated SQL code. The integration test is necessary
 * to test the generated SQL code, as well as test the the return data for 
 * queries is properly formated. Every generated SQL statement must be tested.
 */

// External Libraries
#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

/*
 * Test are named As A1 though Gn (where n is currently an unspecified)
 * number. The capital letter is for a specific class being tested.
 * The order is based on the location of the table for the Model in
 * the database. There are dependecies in the database that force
 * this order.
 *  A - Database connection test
 *  B - OrganizationModel
 *  C - UserModel
 *  D - UserGoalModel
 *  E - NoteModel
 *  F - TaskModel
 *  G - ScheduleItemModel
 */
#define INTEGRATION_TEST_ID_DBCONNECTION    "A"
#define INTEGRATION_TEST_ID_ORGMODEL        "B"
#define INTEGRATION_TEST_ID_USERMODEL       "C"
#define INTEGRATION_TEST_ID_GOALMODEL       "D"
#define INTEGRATION_TEST_ID_NOTEMODEL       "E"
#define INTEGRATION_TEST_ID_TASKMODEL       "F"
#define INTEGRATION_TEST_ID_EVENTMODEL      "G"

// Project Header Files
#include "CommandLineParser.h"
#include "commonTestValues.h"
//#include "integration_test_NoteModel.h"
#include "integration_test_OrganizationModel.h"
#include "integration_test_ScheduleItemModel.h"
//#include "integration_test_TaskModel.h"
#include "integration_test_dbConnection.h"
//#include "integration_test_UserGoalModel.h"
#include "integration_test_UserModel.h"

// Standard C++ Header Files

/*
 * All of the DBInterface classes need access to the programOptions global variable for the
 * MySQL user name and password, as well as the database name and other connection details.
 */
ProgramOptions programOptions;

int main(int argc, char* argv[])
{
    int res;
    doctest::Context context;

    try {
		if (const auto progOptions = parseCommandLine(argc, argv); progOptions.has_value())
		{
			programOptions = *progOptions;
            // Force it to use the test database, not the production database.
            programOptions.mySqlDBName = "test_ptsdb";

            // User a common date to reduce the differences in the regression test
            // output. The date chosen is the date development started.
            common::initCommonTestValues("2024-05-14 08:31:53");

            context.setOption("order-by", "name");

            context.applyCommandLine(argc, argv);

            res = context.run(); // run
        }
        else
		{
			if (progOptions.error() != CommandLineStatus::HelpRequested)
			{
				return EXIT_FAILURE;
			}
		}
    } catch (const std::exception& err) {
        std::cerr << "Error: Test Program terminated abnormally!" << err.what() << std::endl;
        return EXIT_FAILURE;
    }
     
    return res;
}

