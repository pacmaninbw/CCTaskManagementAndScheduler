#ifndef TESTDBCONNECTION_H
#define TESTDBCONNECTION_H

// Project Header Files
#include "CommandLineParser.h"
#include "commonTestValues.h"

// External Libraries
#include <boost/asio.hpp>
#include <boost/mysql.hpp>

// Standard C++ Header Files
#include <format>
#include <iostream>
#include <memory>
#include <optional>

class TestDBConnection
{
public:
    TestDBConnection();
    ~TestDBConnection() = default;
    void debugShowVariables(std::string functionName) const noexcept;
    bool runTestConnect();
    void testAllConnections() { m_testProductionConn = true; };
    bool hasFormatOptions() const { return m_formatOpts.has_value(); };
    bool isVerboseOutput() const { return m_verboseOutput; };
    bool isSelfTest() const { return m_selfTest; };
    bool isForcingErrors() const { return m_forceError; };
    bool isForcingExcpetions() const { return m_forceException; };
    std::string getAllErrorMessages() const noexcept { return m_errorMessages; };
    bool isConnectingToProductionDB() const { return m_testProductionConn; };
    void setForceException() { m_forceException = true; };

private:
    void initConnectionData(ProgramOptions &po);
    boost::mysql::format_options getConnectionFormatOptsAsync();
    boost::asio::awaitable<boost::mysql::format_options> coRoutineGetFormatOptions();
    void appendErrorMessage(const std::string &newError)
    {
        m_errorMessages.append(newError);
        m_errorMessages.append("\n");
    };

    std::string m_errorMessages;
    boost::mysql::connect_params m_dbConnection;
    bool m_verboseOutput;
    bool m_forceError;
    bool m_forceException;
    bool m_selfTest;
    bool m_testProductionConn;
    std::optional<boost::mysql::format_options> m_formatOpts;
};

#endif