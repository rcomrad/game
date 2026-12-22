#include "file_parser.hpp"

bool
core::read(std::ifstream& a_file, int& a_num)
{
    std::string temp;
    if (!basicRead(a_file, temp))
    {
        return false;
    }
    a_num = std::stoi(temp);
    return true;
}

bool
core::read(std::ifstream& a_file, unsigned& a_num)
{
    std::string temp;
    if (!basicRead(a_file, temp))
    {
        return false;
    }
    a_num = std::stoul(temp);
    return true;
}

bool
core::read(std::ifstream& a_file, float& a_num)
{
    std::string temp;
    if (!basicRead(a_file, temp))
    {
        return false;
    }
    a_num = std::stof(temp);
    return true;
}

bool
core::read(std::ifstream& a_file, std::string& a_str)
{
    if (!basicRead(a_file, a_str))
    {
        return false;
    }
    return true;
}


bool
basicRead(std::ifstream& a_file, std::string& a_data)
{
    a_data.clear();
    while (a_file >> a_data)
    {
        if (a_data.empty())
        {
            continue;
        }
        return !(a_data == "[" || a_data == "]");
    }
    return false;
}

void
arrayBeginAssert(std::ifstream& a_file)
{
    std::string begin_char;
    auto res = basicRead(a_file, begin_char);
    if (res || begin_char != "[")
    {
        THROW("Unexpected array begin: no [ character");
    }
}
