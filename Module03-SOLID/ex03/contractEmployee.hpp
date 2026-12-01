#pragma once

#include "employee.hpp"

class ContractEmployee : public Employee
{
	private:
		size_t _absenceHours;

	public:
		ContractEmployee(std::string name, size_t hourlyValue) : Employee(name, hourlyValue), _absenceHours(0) {}
		virtual ~ContractEmployee() {}

		inline void registerAbsence(size_t hours) {
			_absenceHours += hours;
		}

		EmployeeRecord executeWorkDay() override
		{
			EmployeeRecord record = {0, 0};

			if (_absenceHours > HOURS_PER_DAY_OF_WORK) {
				_absenceHours -= HOURS_PER_DAY_OF_WORK;
			} else {
				record.workedHours += HOURS_PER_DAY_OF_WORK - _absenceHours;
				_absenceHours = 0;
			}
			
			return record;
		}
};