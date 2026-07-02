#include "storage.h"

#include <fstream>

std::string readEncryptedToken(
    const std::string& mountPoint)
{
    std::ifstream file(
        mountPoint + "/token.enc");

    if(!file)
        return "";

    std::string token;

    file >> token;

    return token;
}

bool saveBackupToken(
    const std::string& token)
{
    std::ofstream file(
        "backup_token.enc");

    if(!file)
        return false;

    file << token;

    return true;
}

std::string readBackupToken()
{
    std::ifstream file(
        "backup_token.enc");

    if(!file)
        return "";

    std::string token;

    file >> token;

    return token;
}

bool saveEncryptedToken(
    const std::string& token,
    const std::string& mountPoint)
{
    std::ofstream file(
        mountPoint +
        "/token.enc");

    if(!file)
        return false;

    file << token;

    return true;
}

bool saveRecoveryKey(
    const std::string& key)
{
    std::ofstream file(
        "recovery.key");

    if(!file)
        return false;

    file << key;

    return true;
}

std::string readRecoveryKey()
{
    std::ifstream file(
        "recovery.key");

    if(!file)
        return "";

    std::string key;

    file >> key;

    return key;
}