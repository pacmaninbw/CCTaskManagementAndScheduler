#ifndef UNIT_TEST_COMMANDLINEPARSER_H_
#define UNIT_TEST_COMMANDLINEPARSER_H_

// Project Header Files
#include "CommandLineParser.h"

// External Libraries
#include "doctest.h"

// Standard C++ Header Files
#include <cstdlib>
#include <string>

TEST_CASE(UNIT_TEST_ID_COMMANDLINEPARSER "1 Positive path tests")
{
    char programName[] = "unit_test_commandlneparser";
    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
    const char* environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.1 Simple test program name only.")
    {
        char *test_argv[] = {programName, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE(progOptions.has_value());

        ProgramOptions testProgramOptions = *progOptions;
        REQUIRE(testProgramOptions.progName == "unit_test_commandlneparser");
        REQUIRE(testProgramOptions.mySqlPort == 3306);
        REQUIRE(testProgramOptions.mySqlDBName == "test_ptsdb");
        REQUIRE(testProgramOptions.mySqlUrl == "127.0.0.1");
        REQUIRE_FALSE(testProgramOptions.forceErrors);
        REQUIRE_FALSE(testProgramOptions.forceExceptions);
        REQUIRE_FALSE(testProgramOptions.runUnitTest);
        REQUIRE_FALSE(testProgramOptions.quitFirstFail);
        REQUIRE_FALSE(testProgramOptions.canConnectToDatabase);
        REQUIRE_FALSE(testProgramOptions.showTimeStamps);
        REQUIRE_FALSE(testProgramOptions.verboseOutput);

        if (environmentMySQLUser != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlUser == std::string(environmentMySQLUser));
        }

        if (environmentMySQLPassword != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlPassword == std::string(environmentMySQLPassword));
        }
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.2 Test program name and one boolean argument.")
    {
        char testBoolean[] = "--verbose";
        char *test_argv[] = {programName, testBoolean, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE(progOptions.has_value());

        ProgramOptions testProgramOptions = *progOptions;
        REQUIRE(testProgramOptions.progName == "unit_test_commandlneparser");
        REQUIRE(testProgramOptions.mySqlPort == 3306);
        REQUIRE(testProgramOptions.mySqlDBName == "test_ptsdb");
        REQUIRE(testProgramOptions.mySqlUrl == "127.0.0.1");
        REQUIRE_FALSE(testProgramOptions.forceErrors);
        REQUIRE_FALSE(testProgramOptions.forceExceptions);
        REQUIRE_FALSE(testProgramOptions.runUnitTest);
        REQUIRE_FALSE(testProgramOptions.quitFirstFail);
        REQUIRE_FALSE(testProgramOptions.canConnectToDatabase);
        REQUIRE_FALSE(testProgramOptions.showTimeStamps);
        REQUIRE(testProgramOptions.verboseOutput);

        if (environmentMySQLUser != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlUser == std::string(environmentMySQLUser));
        }

        if (environmentMySQLPassword != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlPassword == std::string(environmentMySQLPassword));
        }
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.3 Test program name and multiple boolean arguments 2 long, 1 short.")
    {
        char testBoolean[] = "--verbose";
        char secondLongBoolean[] = "--force-errors";
        char shortBoolean[] = "-x"; // force exceptions
        char *test_argv[] = {programName, testBoolean, secondLongBoolean, shortBoolean, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE(progOptions.has_value());

        ProgramOptions testProgramOptions = *progOptions;
        REQUIRE(testProgramOptions.progName == "unit_test_commandlneparser");
        REQUIRE(testProgramOptions.mySqlPort == 3306);
        REQUIRE(testProgramOptions.mySqlDBName == "test_ptsdb");
        REQUIRE(testProgramOptions.mySqlUrl == "127.0.0.1");
        REQUIRE(testProgramOptions.forceErrors);
        REQUIRE(testProgramOptions.forceExceptions);
        REQUIRE_FALSE(testProgramOptions.runUnitTest);
        REQUIRE_FALSE(testProgramOptions.quitFirstFail);
        REQUIRE_FALSE(testProgramOptions.canConnectToDatabase);
        REQUIRE_FALSE(testProgramOptions.showTimeStamps);
        REQUIRE(testProgramOptions.verboseOutput);

        if (environmentMySQLUser != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlUser == std::string(environmentMySQLUser));
        }

        if (environmentMySQLPassword != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlPassword == std::string(environmentMySQLPassword));
        }
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.4 Test program name and all booleans.")
    {
        char testBoolean[] = "--verbose";
        char secondLongBoolean[] = "--force-errors";
        char shortBoolean[] = "-x"; // force exceptions
        char quitFirstFail[] = "--quit-first-fail";
        char unitTest[] = "--run-unit-test";
        char *test_argv[] = {programName, testBoolean, secondLongBoolean, shortBoolean, quitFirstFail, unitTest, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE(progOptions.has_value());

        ProgramOptions testProgramOptions = *progOptions;
        REQUIRE(testProgramOptions.progName == "unit_test_commandlneparser");
        REQUIRE(testProgramOptions.mySqlPort == 3306);
        REQUIRE(testProgramOptions.mySqlDBName == "test_ptsdb");
        REQUIRE(testProgramOptions.mySqlUrl == "127.0.0.1");
        REQUIRE(testProgramOptions.forceErrors);
        REQUIRE(testProgramOptions.forceExceptions);
        REQUIRE(testProgramOptions.runUnitTest);
        REQUIRE(testProgramOptions.quitFirstFail);
        REQUIRE_FALSE(testProgramOptions.canConnectToDatabase);
        REQUIRE_FALSE(testProgramOptions.showTimeStamps);
        REQUIRE(testProgramOptions.verboseOutput);

        if (environmentMySQLUser != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlUser == std::string(environmentMySQLUser));
        }

        if (environmentMySQLPassword != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlPassword == std::string(environmentMySQLPassword));
        }
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.5 Test program name override database user with double argument.")
    {
        char dbuserswitch[] = "--mysql-user";
        char newdbUserName[] = "notTheDefaultOrEnvironmentV";
        char *test_argv[] = {programName, dbuserswitch, newdbUserName, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE(progOptions.has_value());

        ProgramOptions testProgramOptions = *progOptions;
        REQUIRE(testProgramOptions.progName == "unit_test_commandlneparser");
        REQUIRE(testProgramOptions.mySqlPort == 3306);
        REQUIRE(testProgramOptions.mySqlDBName == "test_ptsdb");
        REQUIRE(testProgramOptions.mySqlUrl == "127.0.0.1");
        REQUIRE_FALSE(testProgramOptions.forceErrors);
        REQUIRE_FALSE(testProgramOptions.forceExceptions);
        REQUIRE_FALSE(testProgramOptions.runUnitTest);
        REQUIRE_FALSE(testProgramOptions.quitFirstFail);
        REQUIRE_FALSE(testProgramOptions.canConnectToDatabase);
        REQUIRE_FALSE(testProgramOptions.showTimeStamps);
        REQUIRE_FALSE(testProgramOptions.verboseOutput);

        if (environmentMySQLUser != nullptr)
        {
            REQUIRE_FALSE(testProgramOptions.mySqlUser == std::string(environmentMySQLUser));
        }
        REQUIRE(testProgramOptions.mySqlUser == std::string(newdbUserName));

        if (environmentMySQLPassword != nullptr)
        {
            REQUIRE(testProgramOptions.mySqlPassword == std::string(environmentMySQLPassword));
        }
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.6 Test program name and long help switch.")
    {
        char helpSwitch[] = "--help";
        char *test_argv[] = {programName, helpSwitch, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE_FALSE(progOptions.has_value());
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.7 Test program name and short help switch.")
    {
        char helpSwitch[] = "-h";
        char *test_argv[] = {programName, helpSwitch, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE_FALSE(progOptions.has_value());
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "1.8 Test program name override database user and database password with double argument.")
    {
        char dbuserswitch[] = "-u";
        char newdbUserName[] = "notTheDefaultOrEnvironmentV";
        char dbuserpasswordswitch[] = "-p";
        char dbuserpasswordvalue[] = "notTheDefaultOrEnvironmentV";
        char verboseswitch[] = "--verbose";
        char quitfirstfailswitch[] = "-q";
        char *test_argv[] = {programName, dbuserswitch, newdbUserName, dbuserpasswordswitch, dbuserpasswordvalue, verboseswitch, quitfirstfailswitch, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE(progOptions.has_value());

        ProgramOptions testProgramOptions = *progOptions;
        REQUIRE(testProgramOptions.progName == "unit_test_commandlneparser");
        REQUIRE(testProgramOptions.mySqlPort == 3306);
        REQUIRE(testProgramOptions.mySqlDBName == "test_ptsdb");
        REQUIRE(testProgramOptions.mySqlUrl == "127.0.0.1");
        REQUIRE_FALSE(testProgramOptions.forceErrors);
        REQUIRE_FALSE(testProgramOptions.forceExceptions);
        REQUIRE_FALSE(testProgramOptions.runUnitTest);
        REQUIRE(testProgramOptions.quitFirstFail);
        REQUIRE_FALSE(testProgramOptions.canConnectToDatabase);
        REQUIRE_FALSE(testProgramOptions.showTimeStamps);
        REQUIRE(testProgramOptions.verboseOutput);

        if (environmentMySQLUser != nullptr)
        {
            REQUIRE_FALSE(testProgramOptions.mySqlUser == std::string(environmentMySQLUser));
        }
        REQUIRE(testProgramOptions.mySqlUser == std::string(newdbUserName));

        if (environmentMySQLPassword != nullptr)
        {
            REQUIRE_FALSE(testProgramOptions.mySqlPassword == std::string(environmentMySQLPassword));
        }
        REQUIRE(testProgramOptions.mySqlPassword == std::string(dbuserpasswordvalue));
    }
}

TEST_CASE(UNIT_TEST_ID_COMMANDLINEPARSER "2 Negative path tests")
{
    char programName[] = "unit_test_commandlneparser";
//    const char *environmentMySQLUser = std::getenv("CHERNICKSW_PLANNERORGANIZER_DBUSERNAME");
//    const char *environmentMySQLPassword = std::getenv("CHERNICKSW_PLANNERORGANIZER_PASSWORD");

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "2.1 Misspelled long switch.")
    {
        char misspelledSwitch[] = "--verboxe";
        char *test_argv[] = {programName, misspelledSwitch, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE_FALSE(progOptions.has_value());
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "2.1 Missing second argument of MySqlUserName.")
    {
        char dbuserswitch[] = "--mysql-user";
        char *test_argv[] = {programName, dbuserswitch, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE_FALSE(progOptions.has_value());
    }

    SUBCASE(UNIT_TEST_ID_COMMANDLINEPARSER "2.1 Second argument of MySqlUserName replace by switch.")
    {
        char dbuserswitch[] = "-u";
        char dbpasswordswitch[] = "--mysql-password";
        char dbpasswordvalue[] = "Does_nOt_Matter";
        char *test_argv[] = {programName, dbuserswitch, dbpasswordswitch, dbpasswordvalue, nullptr};
        int test_argc = (sizeof(test_argv) / sizeof(*test_argv)) - 1;

        const auto progOptions = parseCommandLine(test_argc, test_argv);
        REQUIRE_FALSE(progOptions.has_value());
    }
}

#endif // UNIT_TEST_COMMANDLINEPARSER_H_
