#include "FileLogger.hpp"
#include "OstreamLogger.hpp"
#include <vector>
#include <iostream>
#include <unistd.h>

int main()
{
    FileLogger fileLogger("test.log");
    OstreamLogger ostreamLogger(std::cout);

    std::vector<ILogger *> loggers;
    loggers.push_back(&fileLogger);
    loggers.push_back(&ostreamLogger);

    std::vector<std::string> messages;
    messages.push_back("Testing loggers");
    messages.push_back("");
    messages.push_back("<-- this is the header");
    messages.push_back("<-- 1 second has passed");
    messages.push_back("EOF");

    std::cout << "Writing with the loggers, wait 2 seconds:\n";

    for (size_t i = 0; i < messages.size(); ++i)
    {
        for (size_t j = 0; j < loggers.size(); ++j)
            loggers[j]->write(messages[i]);

        if (i == 2)
            sleep(1);
    }

    return 0;
}
