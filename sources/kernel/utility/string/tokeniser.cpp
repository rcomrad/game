#include "tokeniser.hpp"

#include "kernel/utility/datastructs/ascii_box.hpp"

core::Tokeniser::Tokeniser(std::string_view const a_str)
    : m_str(a_str), m_cur_pos(0)
{
}

std::string_view
core::Tokeniser::nextToken(std::string_view const a_delimiters)
{
    utils::ASCIIBox delim(a_delimiters);

    shiftPosition(delim, true);
    const auto start = m_cur_pos;
    shiftPosition(delim, false);

    return m_str.substr(start, ++m_cur_pos - start - 1);
}

bool
core::Tokeniser::isFinished() const
{
    return m_cur_pos >= m_str.size();
}

void
core::Tokeniser::shiftPosition(utils::ASCIIBox const& a_delim,
                               bool const a_delimiter_switch)
{
    while (m_cur_pos < m_str.size() &&
           a_delim.get(m_str[m_cur_pos]) == a_delimiter_switch)
    {
        ++m_cur_pos;
    }
}


[
    {}, {}
]
