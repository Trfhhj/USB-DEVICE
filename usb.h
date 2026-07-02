#pragma once

#include <string>

std::string getUUID();

std::string getCapacity();

std::string findDeviceByUUID(
    const std::string& uuid);

std::string getCapacity(
    const std::string& device);

std::string getMountPoint(
    const std::string& device);