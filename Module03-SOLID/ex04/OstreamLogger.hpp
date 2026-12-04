#pragma once

#include "ILogger.hpp"
#include <ostream>
#include <iomanip>

class OstreamLogger : public ILogger
{
	private:
		std::ostream &_output;

	public:
		OstreamLogger(std::ostream &output) : _output(output) {}
		virtual ~OstreamLogger() {}

		void write(std::string str) override
		{
			auto now = std::time(nullptr);
			
			std::stringstream header;
			header << "[" << std::put_time(std::localtime(&now), "%H:%M:%S") << "] ";

			_output << header.str() << str << std::endl;
		}
};