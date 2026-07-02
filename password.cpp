#include "password.h"

#include <unistd.h>
#include <cstdlib>
#include <string>

std::string inputPassword()
{
    const char* pamPassword =
        std::getenv("PAM_AUTHTOK");

    if(pamPassword)
    {
        return std::string(
            pamPassword);
    }

    char* pwd =
        getpass(
            "Enter password: ");

    return std::string(
        pwd);
}