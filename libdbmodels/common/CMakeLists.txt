# Provide the library with all the source files in this directory

target_sources(libdbmodels PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandLineParser.h
    ${CMAKE_CURRENT_SOURCE_DIR}/CommandLineParser.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/commonUtilities.h
    ${CMAKE_CURRENT_SOURCE_DIR}/commonUtilities.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/commonTestValues.h
    ${CMAKE_CURRENT_SOURCE_DIR}/commonTestValues.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/chronoBoostConversions.h
    ${CMAKE_CURRENT_SOURCE_DIR}/chronoBoostConversions.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/TestDBConnection.h
    ${CMAKE_CURRENT_SOURCE_DIR}/TestDBConnection.cpp
)

