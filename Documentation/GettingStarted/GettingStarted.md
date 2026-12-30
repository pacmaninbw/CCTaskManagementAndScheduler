# Getting Started  

The build has been tested in 2 Integrated Development Environments (**IDEs**), Visual Studio Code and QtCreator. The details provided here describe a build done completely in the Ubuntu Terminal.  

## Assumptions  
 1. The build is being performed on Ubuntu 24.04 LTS or a newer version of Ubuntu.  
 2. The build-essential development meta-package has been installed.  
 3. The CMake build system generator has been installed (version 4.5 or higher).

## Prerequisites to build the MyDayPlanner application  
 1. [Install the MariaDB](https://github.com/pacmaninbw/CCTaskManagementAndScheduler/blob/master/Documentation/GettingStarted/InstallMariaDB.md) database server
 2. Install the necessary [libraries and applications](https://github.com/pacmaninbw/CCTaskManagementAndScheduler/blob/master/Documentation/GettingStarted/InstallRequiredLibandApps.md)  
  A. Install the Boost libraries  
  B. Install the Qt library  
  C. Install the SSL library  
  D. Install the lcov and genhtml applications  
 3. Clone the Git Repository  
 4. Edit the MyDayPlanner.conf file  
 5. Copy the MyDayPlanner.conf file to ~/.config/environment.d, you may need to create the environment.d directory if it does not exist.  

## Building the library, running the tests and building the application:

Once all of the prerequisites have been satisfied, building the application requires 2 bash commands. The first creates the build and test system, the second performs the build and runs all the unit and integration tests. If the tests fail, the build of the application will fail.  

**bash**  

```
cmake -S . -B build -G Ninja
cmake --build build
```