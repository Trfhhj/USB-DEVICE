#include "lock.h"

#include <fstream>
#include <ctime>

bool isLocked()
{
    std::ifstream file(
        "lock.dat");

    if(!file)
        return false;

    long long lockUntil;

    file >> lockUntil;

    return std::time(nullptr)
           < lockUntil;
}

void setLock()
{
    std::ofstream file(
        "lock.dat");

    file
        << std::time(nullptr)
           + 300;
}