#include <iostream>

#include "usb.h"
#include "storage.h"
#include "password.h"
#include "cipher.h"
#include "crypto.h"
#include "config_reader.h"
#include "logger.h"

int main()
{
    logEvent("CHANGE PASSWORD");

    std::string uuid = readUUID();
    std::string device = findDeviceByUUID(uuid);

    if(device.empty())
    {
        std::cout << "Device not found\n";
        return 1;
    }

    std::string mountPoint = getMountPoint(device);
    std::string encryptedToken = readEncryptedToken(mountPoint);

    std::cout << "Old password: ";
    std::string oldPass = inputPassword();

    std::string binary = fromHex(encryptedToken);
    std::string token = xorCipher(binary, oldPass);

    if(sha256(token) != readTokenHash())
    {
        std::cout << "Wrong password\n";
        return 1;
    }

    std::cout << "New password: ";
    std::string newPass = inputPassword();

    std::string newEncrypted = xorCipher(token, newPass);
    std::string newHex = toHex(newEncrypted);

    saveEncryptedToken(newHex, mountPoint);

    logEvent("PASSWORD CHANGED");

    std::cout << "UPDATED\n";

    return 0;
}