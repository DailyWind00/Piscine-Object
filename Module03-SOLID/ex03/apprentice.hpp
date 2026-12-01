#pragma once

#include "employee.hpp"

class Apprentice : public Employee
{
	private:
		size_t _absenceHours; // Priority
		size_t _schoolHours;

	public:
		Apprentice(std::string name, size_t hourlyValue) : Employee(name, hourlyValue), _absenceHours(0), _schoolHours(0) {}
		virtual ~Apprentice() {}

	inline void registerAbsence(size_t hours) {
		_absenceHours += hours;
	}

	inline void registerSchoolHours(size_t hours) {
		_schoolHours += hours;
	}

	EmployeeRecord executeWorkDay() override
	{
		EmployeeRecord record = {0, 0};
		size_t remainingHours = HOURS_PER_DAY_OF_WORK;

		// 1. Absence has priority
		if (_absenceHours >= remainingHours) {
			_absenceHours -= remainingHours;
			return record;
		}

		remainingHours -= _absenceHours;
		_absenceHours = 0;

		// 2. School hours have priority over work
		if (_schoolHours >= remainingHours) {
			record.schoolHours = remainingHours;
			_schoolHours -= remainingHours;
			return record;
		}

		remainingHours -= _schoolHours;
		record.schoolHours = _schoolHours;
		_schoolHours = 0;

		// 3. Remaining hours are worked
		record.workedHours = remainingHours;

		return record;
	}
};