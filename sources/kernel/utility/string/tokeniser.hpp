#pragma once

#include <string_view>

namespace utils
{
class ASCIIBox;
}

namespace core
{

class Tokeniser
{
public:
    Tokeniser(std::string_view const a_str);

    std::string_view nextToken(std::string_view const a_delimiters);

    bool isFinished() const;

private:
    std::string_view const m_str;
    size_t m_cur_pos;

    void shiftPosition(utils::ASCIIBox const& a_delim,
                       bool const a_delimiter_switch);
};

} // namespace core
