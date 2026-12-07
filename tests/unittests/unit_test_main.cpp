#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

#define UNIT_TEST_ID_GOAL   "E"
/*
 * Perform unit tests and integration tests on the database models and the
 * database queries.
 */

// Project Header Files
#include "CommandLineParser.h"
#include "commonTestValues.h"
//#include "unit_test_GoalQueryProcessor.h"
#include "unit_test_NoteModel.h"
//#include "unit_test_NoteQueryProcessor.h"
#include "unit_test_OrganizationModel.h"
#include "unit_test_OrganizationQueryProcessor.h"
//#include "unit_test_ScheduleItemModel.h"
//#include "unit_test_ScheduleItemQueryProcessor.h"
//#include "unit_test_TaskModel.h"
//#include "unit_test_TaskQueryProcessor.h"
#include "unit_test_UserGoalModel.h"
#include "unit_test_UserModel.h"
#include "unit_test_UserQueryProcessor.h"

// Standard C++ Header Files
#include <exception>
#include <format>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <variant>
#include <vector>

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

            // User a common date to reduce the differences in the regression test
            // output. The date chosen is the date development started.
            common::initCommonTestValues("2024-05-14 08:31:53");

            /*
             *
             * Test are named As A1 though Mn (where n is currently an unspecified)
             * number. The capital letter is for a specific class being tested.
             * The order is based on the location of the table for the Model in
             * the database. There are dependecies in the database that force
             * this order.
             *  A - OrganizationModel
             *  B - OrganizationQueryProcessor
             *  C - UserModel
             *  D - UserQueryProcessor
             *  E - UserGoalModel
             *  F - GoalQueryProcessor
             *  G - NoteModel
             *  H - NoteQueryProcessor
             *  I - TaskModel
             *  J - TaskQueryProcessor
             *  L - ScheduleItemModel
             *  M - ScheduleItemQueryProcessor
             *
             */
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

