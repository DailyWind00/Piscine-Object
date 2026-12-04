#pragma once

#include <string>

class ILogger
{
	public:
		virtual ~ILogger() = default;

		virtual void write(std::string str) = 0;
};