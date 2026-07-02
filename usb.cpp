#include "usb.h"

#include <cstdio>
#include <string>
#include <algorithm>

static std::string runCommand(const std::string& cmd)
{
    FILE* pipe = popen(cmd.c_str(), "r");

    if (!pipe)
        return "";

    char buffer[256];
    std::string result;

    while (fgets(buffer, sizeof(buffer), pipe))
        result += buffer;

    pclose(pipe);

    result.erase(
        std::remove(result.begin(),
                    result.end(),
                    '\n'),
        result.end());

    return result;
}

std::string getUUID()
{
    return runCommand(
        "lsblk -o UUID -n | grep -v '^$' | tail -1");
}

std::string getCapacity()
{
    return runCommand(
        "lsblk -b -o SIZE -n | tail -1");
}

std::string findDeviceByUUID(
    const std::string& targetUUID)
{
    FILE* pipe =
        popen(
        "lsblk -o NAME,UUID -nr",
        "r");

    if(!pipe)
        return "";

    char buffer[256];

    while(fgets(
          buffer,
          sizeof(buffer),
          pipe))
    {
        std::string line =
            buffer;

        size_t pos =
            line.find(' ');

        if(pos == std::string::npos)
            continue;

        std::string name =
            line.substr(0,pos);

        std::string uuid =
            line.substr(pos+1);

        uuid.erase(
            std::remove(
                uuid.begin(),
                uuid.end(),
                '\n'),
            uuid.end());

        if(uuid == targetUUID)
        {
            pclose(pipe);

            return "/dev/" + name;
        }
    }

    pclose(pipe);

    return "";
}

std::string getCapacity(
    const std::string& device)
{
    std::string cmd =
        "lsblk -b -o SIZE -nr "
        + device;

    return runCommand(cmd);
}

std::string getMountPoint(
    const std::string& device)
{
    std::string cmd =
        "lsblk -o MOUNTPOINT -nr "
        + device;

    return runCommand(cmd);
}

