#include "config_reader.h"

#include <fstream>
#include <sstream>

std::string readTokenHash()
{
    std::ifstream file("config.json");

    if(!file)
        return "";

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string text =
        buffer.str();

    size_t pos =
        text.find("token_hash");

    if(pos == std::string::npos)
        return "";

    pos = text.find(":", pos);

    if(pos == std::string::npos)
        return "";

    pos++;

    while(pos < text.size() &&
         (text[pos] == ' ' ||
          text[pos] == '"' ))
    {
        pos++;
    }

    std::string hash;

    while(pos < text.size() &&
          text[pos] != '"' &&
          text[pos] != '\n')
    {
        hash += text[pos];
        pos++;
    }

    return hash;
}

std::string readUUID()
{
    std::ifstream file("config.json");

    if(!file)
        return "";

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string text = buffer.str();

    size_t pos = text.find("uuid");

    if(pos == std::string::npos)
        return "";

    pos = text.find(":", pos);

    pos++;

    while(pos < text.size() &&
         (text[pos] == ' ' ||
          text[pos] == '"'))
    {
        pos++;
    }

    std::string uuid;

    while(pos < text.size() &&
          text[pos] != '"')
    {
        uuid += text[pos];
        pos++;
    }

    return uuid;
}

std::string readCapacity()
{
    std::ifstream file("config.json");

    if(!file)
        return "";

    std::stringstream buffer;
    buffer << file.rdbuf();

    std::string text = buffer.str();

    size_t pos = text.find("capacity");

    if(pos == std::string::npos)
        return "";

    pos = text.find(":", pos);

    pos++;

    while(pos < text.size() &&
         (text[pos] == ' ' ||
          text[pos] == '"'))
    {
        pos++;
    }

    std::string capacity;

    while(pos < text.size() &&
          text[pos] != '"')
    {
        capacity += text[pos];
        pos++;
    }

    return capacity;
}