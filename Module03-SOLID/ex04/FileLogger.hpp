#pragma once

#include "ILogger.hpp"
#include <fstream>
#include <iomanip>
#include <stdexcept>

class FileLogger : public ILogger
{
	private:
		std::ofstream _file;

	public:
		FileLogger(const std::string &filename) : _file(filename)
		{
			if (!_file.is_open())
				throw std::invalid_argument("Unable to open file");
		}
		virtual ~FileLogger()
		{
			_file.close();
		}

		void write(std::string str) override
		{
			auto now = std::time(nullptr);
			
			std::stringstream header;
			header << "[" << std::put_time(std::localtime(&now), "%H:%M:%S") << "] ";

			_file << header.str() << str << std::endl;
		}
};