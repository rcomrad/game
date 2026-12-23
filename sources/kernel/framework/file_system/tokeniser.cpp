#include "tokeniser.hpp"

core::Tokeniser::Tokeniser(std::string_view const a_str)
    : m_str(a_str), m_cur_pos(0)
{
    m_delimiter_table.fill(false);
}

std::string_view
core::Tokeniser::nextToken(std::string_view const a_delimiters)
{
    setDelimTable(a_delimiters, true);

    shiftPosition(true);
    const auto start = m_cur_pos;

    shiftPosition(false);

    setDelimTable(a_delimiters, false);

    return m_str.substr(start, ++m_cur_pos - start - 1);
}

bool
core::Tokeniser::isFinished() const
{
    return m_cur_pos >= m_str.size();
}

void
core::Tokeniser::setDelimTable(std::string_view const a_delimiters,
                               bool const a_value)
{
    for (char c : a_delimiters)
    {
        m_delimiter_table[static_cast<unsigned char>(c)] = a_value;
    }
}

void
core::Tokeniser::shiftPosition(bool const a_delimiter_switch)
{
    while (m_cur_pos < m_str.size() &&
           m_delimiter_table[static_cast<unsigned char>(m_str[m_cur_pos])] ==
               a_delimiter_switch)
    {
        ++m_cur_pos;
    }
}
