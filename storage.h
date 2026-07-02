#pragma once

#include <string>

bool saveEncryptedToken(
    const std::string& token,
    const std::string& mountPoint);

std::string readEncryptedToken(
    const std::string& mountPoint);

bool saveBackupToken(
    const std::string& token);

std::string readBackupToken();

bool saveRecoveryKey(
    const std::string& key);

std::string readRecoveryKey();