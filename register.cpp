#include <iostream>
#include <fstream>

#include "usb.h"
#include "token.h"
#include "crypto.h"
#include "config.h"
#include "storage.h"
#include "password.h"
#include "cipher.h"
#include "recovery.h"
#include "logger.h"

int main()
{
    if(std::ifstream("config.json"))
    {
        std::cout << "Already registered\n";
        return 1;
    }

    logEvent("REGISTER START");

    std::string uuid = getUUID();
    std::string device = findDeviceByUUID(uuid);

    if(device.empty())
    {
        std::cout << "USB not found\n";
        return 1;
    }

    std::string capacity = getCapacity(device);
    std::string mountPoint = getMountPoint(device);

    std::string token = generateToken();

    std::cout << "Set password: ";
    std::string password = inputPassword();

    // encrypt token
    std::string encrypted = xorCipher(token, password);
    std::string hexToken = toHex(encrypted);

    // hash from RAW token
    std::string tokenHash = sha256(token);

    // recovery
    std::string recoveryKey = generateRecoveryKey();

    std::string backupRaw = xorCipher(hexToken, recoveryKey);
    std::string backupHex = toHex(backupRaw);

    saveConfig(uuid, capacity, tokenHash);
    saveEncryptedToken(hexToken, mountPoint);
    saveBackupToken(backupHex);
    saveRecoveryKey(recoveryKey);

    logEvent("REGISTER SUCCESS");

    std::cout << "REGISTERED OK\n";
    std::cout << "RECOVERY KEY: " << recoveryKey << "\n";

    return 0;
}