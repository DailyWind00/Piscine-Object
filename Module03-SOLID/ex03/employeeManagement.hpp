#pragma once

#include "employee.hpp"
#include <iostream>
#include <map>

#define BLUE   "\033[1;34m"
#define ORANGE "\033[1;38;5;208m"
#define PURPLE "\033[1;35m"
#define GREEN  "\033[1;32m"
#define GRAY   "\033[0;90m"
#define OFF    "\033[0m"

typedef std::map<Employee *, EmployeeRecord> EmployeeMap; // Employee, hour worked this month

class EmployeeManager
{
	private:
		EmployeeMap _employees;

	public:
		EmployeeManager() {}
		~EmployeeManager() {}

		void addEmployee(Employee *employee)
		{
			if (employee)
				_employees.insert(EmployeeMap::value_type(employee, {0, 0}));
		}

		void removeEmployee(Employee *employee)
		{
			if (employee)
				_employees.erase(employee);
		}

		void executeWorkday()
		{
			for (EmployeeMap::value_type &employeePair : _employees)
			{
				EmployeeRecord workRecord = employeePair.first->executeWorkDay();
				employeePair.second.workedHours += workRecord.workedHours;
				employeePair.second.schoolHours += workRecord.schoolHours;
			}
		}

		// Call this only at the end of a month, as it reset the hours worked
		void calculatePayroll()
		{
			for (EmployeeMap::value_type &employeePair : _employees)
			{
				const Employee *employee = employeePair.first;
				const EmployeeRecord &employeeRecord = employeePair.second;

				int value = employeeRecord.workedHours * employee->getHourlyValue();
				value += employeeRecord.schoolHours * employee->getHourlyValue() / 2;

				std::cout << BLUE << employeePair.first->getName() << OFF
					<< " has worked " << ORANGE << employeeRecord.workedHours << OFF
					<< " hours and studied " << PURPLE << employeeRecord.schoolHours << OFF
					<< " hours for a total of " << GREEN << value << OFF
					<< " $ " << GRAY << "(" << employee->getHourlyValue() << "$/h)" << OFF
					<< std::endl;

				employeePair.second = {0, 0}; // Reset hours worked
			}
		}
};