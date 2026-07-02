#include "config.h"

#include <fstream>

bool saveConfig(
    const std::string& uuid,
    const std::string& capacity,
    const std::string& tokenHash)
{
    std::ofstream file("config.json");

    if(!file)
        return false;

    file <<
"{\n"
"    \"uuid\":\"" << uuid << "\",\n"
"    \"capacity\":\"" << capacity << "\",\n"
"    \"token_hash\":\"" << tokenHash << "\"\n"
"}\n";

    return true;
}