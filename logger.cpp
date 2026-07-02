#include "logger.h"

#include <fstream>
#include <ctime>

void logEvent(
    const std::string& message)
{
    std::ofstream log(
        "auth.log",
        std::ios::app);

    time_t now =
        time(nullptr);

    char buffer[100];

    strftime(
        buffer,
        sizeof(buffer),
        "%Y-%m-%d %H:%M:%S",
        localtime(&now));

    log
        << buffer
        << " | "
        << message
        << "\n";
}
