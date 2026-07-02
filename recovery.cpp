#include "recovery.h"
#include <random>

std::string generateRecoveryKey()
{
    const std::string chars =
        "abcdefghijklmnopqrstuvwxyz"
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "0123456789";

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, chars.size() - 1);

    std::string key;
    key.reserve(16);

    for(int i = 0; i < 16; i++)
        key += chars[dist(gen)];

    return key;
}