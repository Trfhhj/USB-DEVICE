#include "token.h"

#include <random>

std::string generateToken()
{
    const std::string chars =
        "0123456789"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz";

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<>
        dist(0, chars.size() - 1);

    std::string token;

    for(int i = 0; i < 32; i++)
    {
        token += chars[dist(gen)];
    }

    return token;
}
