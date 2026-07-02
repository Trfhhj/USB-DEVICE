#pragma once

#include <string>

std::string xorCipher(
    const std::string& text,
    const std::string& key);

std::string toHex(
    const std::string& data);

std::string fromHex(
    const std::string& hex);