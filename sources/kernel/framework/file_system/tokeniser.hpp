#pragma once

#include <array>
#include <string_view>

namespace core
{

class Tokeniser
{
public:
    Tokeniser(std::string_view const a_str);

    std::string_view nextToken(std::string_view const a_delimiters);

    bool isFinished() const;

private:
    std::array<bool, 128> m_delimiter_table;
    std::string_view const m_str;
    size_t m_cur_pos;

    void setDelimTable(std::string_view const a_delimiters, bool const a_value);
    void shiftPosition(bool const a_delimiter_switch);
};

} // namespace core
