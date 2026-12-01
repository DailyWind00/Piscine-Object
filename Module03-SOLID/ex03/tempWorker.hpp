#pragma once

#include "employee.hpp"

class TempWorker : public Employee
{
	private:
		size_t _mobilizedHours;

	public:
		TempWorker(std::string name, size_t hourlyValue) : Employee(name, hourlyValue), _mobilizedHours(0) {}
		virtual ~TempWorker() {}

		inline void mobilize(size_t hours) {
			_mobilizedHours += hours;
		}

		EmployeeRecord executeWorkDay() override
		{
			EmployeeRecord record = {0, 0};

			if (_mobilizedHours < HOURS_PER_DAY_OF_WORK) {
				record.workedHours = _mobilizedHours;
				_mobilizedHours = 0;
			} else {
				record.workedHours = HOURS_PER_DAY_OF_WORK;
				_mobilizedHours -= HOURS_PER_DAY_OF_WORK;
			}

			return record;
		}
};