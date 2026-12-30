# CCTaskManagementAndScheduler
Personal planner, organizer and scheduler task management system using C++23, CMake, QT and MySQL

The [reasons](https://github.com/pacmaninbw/CCTaskManagementAndScheduler/blob/master/Documentation/Background.md) for starting this project.  

## The current version of the tool  

I have been using this planner since January of 2026 to organize my development of the planner.  

![Planner User Dashboard](images/PlannerDashboardView_06232026.png)

## Getting Started  

How to set your system up to build the planner contains more complexity than should be included in a simple README file. Detailed instructions on how to set up the build system in the [Getting Started documentation](https://github.com/pacmaninbw/CCTaskManagementAndScheduler/blob/master/Documentation/GettingStarted/GettingStarted.md) page.

## Code Reviews  

Significant portions of the code were posted on the [Stack Overflow Code Review community](https://codereview.stackexchange.com/) July 7, 2026 through July 9, 2026. Issues found in those code reviews are currently being recorded.  
 - [A SQL Database to implement a per day at a view planner](https://codereview.stackexchange.com/questions/302562/a-sql-database-to-implement-a-per-day-at-a-view-planner)  
 - [The ScheduleItemModel implementation in the view per day planner](https://codereview.stackexchange.com/questions/302564/the-scheduleitemmodel-implementation-in-the-view-per-day-planner)  
 - [Follow up to Self / Unit test of polymorphic database model](https://codereview.stackexchange.com/questions/302569/follow-up-to-self-unit-test-of-polymorphic-database-model)  
 - [A second regression test of the polymorphic c++ database access classes](https://codereview.stackexchange.com/questions/302570/a-second-regression-test-of-the-polymorphic-c-database-access-classes)  
 - [A Qt C++ application: The schedule window in the day per view planner](https://codereview.stackexchange.com/questions/302590/a-qt-c-application-the-schedule-window-in-the-day-per-view-planner)  


## Test Coverage  

Currently rebuilding all testing using CTests and doctest.

## Development Environment  
 - Ubuntu 24.04  
 - g++ 14.2.0  
 - C++23
 - Qt 6.10.3  
 - cmake 4.5
 - ctest 4.5
 - doctest 2.5
 - Boost 187  
 - mariadb  Ver 15.1 Distrib 10.11.14-MariaDB

