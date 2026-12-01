#pragma once

#include <string>
#include <stdexcept>

#define HOURS_PER_DAY_OF_WORK 7

struct EmployeeRecord
{
    size_t workedHours;
    size_t schoolHours;
};

class Employee
{
	private:
		std::string _name;
		size_t 		_hourlyValue;

	public:
		Employee(std::string name, size_t hourlyValue) : _name(name), _hourlyValue(hourlyValue) {}
		virtual ~Employee() {}

		virtual EmployeeRecord executeWorkDay() = 0;

		inline std::string getName() const {
			return _name;
		}

		inline size_t getHourlyValue() const {
			return _hourlyValue;
		}
};