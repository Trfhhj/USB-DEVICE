#include <iostream>
#include <thread>
#include <chrono>

#include "lock.h"
#include "usb.h"
#include "password.h"
#include "crypto.h"
#include "config_reader.h"
#include "logger.h"
#include "storage.h"
#include "cipher.h"

int main()
{
    logEvent("AUTH START");

    if(isLocked())
    {
        std::cout << "LOCKED\n";
        return 1;
    }

    std::string uuid = readUUID();
    std::string capacity = readCapacity();
    std::string savedHash = readTokenHash();

    std::string device = findDeviceByUUID(uuid);

    if(device.empty())
    {
        std::cout << "Access denied\n";
        return 1;
    }

    std::string mountPoint = getMountPoint(device);
    std::string encryptedToken = readEncryptedToken(mountPoint);

    if(encryptedToken.empty())
    {
        std::cout << "No token\n";
        return 1;
    }

    bool ok = false;

    for(int i = 1; i <= 3; i++)
    {
        std::cout << "Attempt " << i << "/3\n";

        std::string password = inputPassword();

        std::string binary = fromHex(encryptedToken);
        std::string token = xorCipher(binary, password);

        if(sha256(token) == savedHash)
        {
            ok = true;
            break;
        }

        std::this_thread::sleep_for(std::chrono::seconds(i * 2));
    }

    if(!ok)
    {
        setLock();
        std::cout << "ACCESS DENIED\n";
        return 1;
    }

    std::cout << "ACCESS GRANTED\n";
    return 0;
}