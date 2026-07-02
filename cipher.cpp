#include "cipher.h"

#include <sstream>
#include <iomanip>

std::string xorCipher(
    const std::string& text,
    const std::string& key)
{
    std::string result = text;

    if(key.empty())
    {
        return "";
    }

    for(size_t i = 0;
        i < text.size();
        i++)
    {
        result[i] =
            text[i]
            ^
            key[i % key.size()];
    }

    return result;
}

std::string toHex(
    const std::string& data)
{
    std::stringstream ss;

    for(unsigned char c : data)
    {
        ss
            << std::hex
            << std::setw(2)
            << std::setfill('0')
            << (int)c;
    }

    return ss.str();
}

std::string fromHex(
    const std::string& hex)
{
    std::string result;

    for(size_t i = 0;
        i < hex.length();
        i += 2)
    {
        std::string byte =
            hex.substr(i,2);

        char chr =
            (char)strtol(
                byte.c_str(),
                nullptr,
                16);

        result += chr;
    }

    return result;
}