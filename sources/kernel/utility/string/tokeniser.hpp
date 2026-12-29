#pragma once

#include "kernel/utility/datastructs/ascii_box.hpp"

#include <optional>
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
    Tokeniser(std::string_view const a_str,
              std::string_view const a_whitespaces = ",: \t\n\r\0");

    std::optional<std::string_view> nextToken();
    std::vector<std::string_view> sequenceRead(char const a_begin,
                                               char const a_end,
                                               char const a_);

    bool consume(char const a_ch);
    std::optional<std::string_view> getLine(char const a_ch);
    bool isFinished() const;

private:
    utils::ASCIIBox m_whitespaces;
    std::string_view const m_str;
    size_t m_cur_pos;

    bool shiftPosition(bool const a_delimiter_switch);
};

} // namespace core
