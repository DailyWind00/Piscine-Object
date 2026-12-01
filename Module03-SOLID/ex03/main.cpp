
#include "employeeManagement.hpp"
#include "tempWorker.hpp"
#include "contractEmployee.hpp"
#include "apprentice.hpp"

#include <iostream>
#include <iomanip>
#include <string>

#define PASS "\033[1;32m[PASS]\033[0m"
#define FAIL "\033[1;31m[FAIL]\033[0m"

static int testsPassed = 0;
static int testsFailed = 0;

static void print_section(const std::string &name)
{
    std::cout << "\n\033[1;36m========== " << name
              << " ==========\033[0m\n";
}

static void test_record(
    const std::string &name,
    const EmployeeRecord &actual,
    size_t expectedWorked,
    size_t expectedSchool)
{
    bool passed = actual.workedHours == expectedWorked
               && actual.schoolHours == expectedSchool;

    std::cout << (passed ? PASS : FAIL) << " " << name;

    if (!passed)
    {
        std::cout << " | Expected: worked=" << expectedWorked
                  << ", school=" << expectedSchool
                  << " | Got: worked=" << actual.workedHours
                  << ", school=" << actual.schoolHours;
        testsFailed++;
    }
    else
        testsPassed++;

    std::cout << '\n';
}

int main()
{
    // =========================================================
    // TempWorker
    // =========================================================

    print_section("TempWorker");

    TempWorker temp("Temporary Worker", 20);

    temp.mobilize(4);
    test_record("Mobilized for 4 hours",
        temp.executeWorkDay(), 4, 0);

    temp.mobilize(10);
    test_record("Mobilized for 10 hours (first day)",
        temp.executeWorkDay(), 7, 0);

    test_record("Remaining mobilization hours (second day)",
        temp.executeWorkDay(), 3, 0);

    test_record("No remaining mobilization",
        temp.executeWorkDay(), 0, 0);


    // =========================================================
    // ContractEmployee
    // =========================================================

    print_section("ContractEmployee");

    ContractEmployee contract("Contract Employee", 30);

    test_record("Normal workday",
        contract.executeWorkDay(), 7, 0);

    contract.registerAbsence(3);
    test_record("3 hours of absence",
        contract.executeWorkDay(), 4, 0);

    contract.registerAbsence(10);
    test_record("10 hours of absence (first day)",
        contract.executeWorkDay(), 0, 0);

    test_record("Remaining absence hours (second day)",
        contract.executeWorkDay(), 4, 0);


    // =========================================================
    // Apprentice
    // =========================================================

    print_section("Apprentice");

    Apprentice apprentice("Apprentice", 20);

    apprentice.registerSchoolHours(3);
    test_record("3 school hours",
        apprentice.executeWorkDay(), 4, 3);

    apprentice.registerAbsence(2);
    apprentice.registerSchoolHours(3);
    test_record("2 absence + 3 school hours",
        apprentice.executeWorkDay(), 2, 3);

    apprentice.registerAbsence(3);
    apprentice.registerSchoolHours(5);
    test_record("3 absence + 5 school hours",
        apprentice.executeWorkDay(), 0, 4);

	test_record("Remaining school hours",
		apprentice.executeWorkDay(), 6, 1);

	apprentice.registerAbsence(10);
	apprentice.registerSchoolHours(5);

	test_record("10 absence + 5 school hours (first day)",
		apprentice.executeWorkDay(), 0, 0);

	test_record("Remaining absence and school hours",
		apprentice.executeWorkDay(), 0, 4);

	test_record("Remaining school hours (third day)",
   		apprentice.executeWorkDay(), 6, 1);


    // =========================================================
    // EmployeeManager
    // =========================================================

    print_section("EmployeeManager");

    TempWorker managerTemp("Manager Temp", 20);
    ContractEmployee managerContract("Manager Contract", 30);
    Apprentice managerApprentice("Manager Apprentice", 20);

    EmployeeManager manager;

    manager.addEmployee(&managerTemp);
    manager.addEmployee(&managerContract);
    manager.addEmployee(&managerApprentice);

    // Configure each employee before the first workday.
    managerTemp.mobilize(10);
    managerContract.registerAbsence(3);
    managerApprentice.registerSchoolHours(3);

    std::cout << "\nExecuting first workday...\n";
    manager.executeWorkday();

    std::cout << "Executing second workday...\n";
    manager.executeWorkday();

    std::cout << "\nCalculating payroll...\n";
    manager.calculatePayroll();

    // Expected payroll:
    // Manager Temp:       10 worked hours * 20 = 200
    // Manager Contract:   11 worked hours * 30 = 330
    // Manager Apprentice: 11 worked hours * 20
    //                     + 3 school hours * 10 = 250

    // Remove an employee and execute another day.
    manager.removeEmployee(&managerTemp);

    std::cout << "\nExecuting another workday after removing Manager Temp...\n";
    manager.executeWorkday();

    std::cout << "\nCalculating remaining payroll...\n";
    manager.calculatePayroll();


    // =========================================================
    // Summary
    // =========================================================

    print_section("Test Summary");

    std::cout << "Tests passed: \033[1;32m" << testsPassed << "\033[0m\n";
    std::cout << "Tests failed: \033[1;31m" << testsFailed << "\033[0m\n";

    std::cout << "Total tests:  " << testsPassed + testsFailed << '\n';

    if (testsFailed == 0)
        std::cout << "\033[1;32mAll tests passed!\033[0m\n";
    else
        std::cout << "\033[1;31mSome tests failed.\033[0m\n";

    return testsFailed != 0;
}
