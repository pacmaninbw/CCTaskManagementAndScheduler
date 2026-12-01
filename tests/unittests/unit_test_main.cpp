#define DOCTEST_CONFIG_IMPLEMENT
#include "doctest.h"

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
//#include "unit_test_OrganizationQueryProcessor.h"
#include "unit_test_ScheduleItemModel.h"
//#include "unit_test_ScheduleItemQueryProcessor.h"
#include "unit_test_TaskModel.h"
//#include "unit_test_TaskQueryProcessor.h"
#include "unit_test_UserGoalModel.h"
#include "unit_test_UserModel.h"
//#include "unit_test_UserQueryProcessor.h"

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
//    bool allTestsPassed = true;

    int res;
    doctest::Context context;

    try {
		if (const auto progOptions = parseCommandLine(argc, argv); progOptions.has_value())
		{
			programOptions = *progOptions;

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

