#include <iostream>

#include "usb.h"
#include "storage.h"
#include "config.h"
#include "config_reader.h"
#include "logger.h"
#include "cipher.h"
#include "recovery.h"

int main()
{
    logEvent("RESTORE START");

    std::string backupHex = readBackupToken();

    if(backupHex.empty())
    {
        std::cout << "Backup not found\n";
        return 1;
    }

    std::string recoveryKey = readRecoveryKey();

    std::string backupRaw = fromHex(backupHex);
    std::string hexToken = xorCipher(backupRaw, recoveryKey);

    std::string uuid = getUUID();
    std::string device = findDeviceByUUID(uuid);

    std::string mountPoint = getMountPoint(device);

    saveEncryptedToken(hexToken, mountPoint);

    logEvent("RESTORE SUCCESS");

    std::cout << "RESTORED\n";

    return 0;
}