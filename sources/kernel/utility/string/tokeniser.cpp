#include "tokeniser.hpp"

core::Tokeniser::Tokeniser(std::string_view const a_str,
                           std::string_view const a_whitespaces)
    : m_whitespaces(a_whitespaces), m_str(a_str), m_cur_pos(0)
{
}

std::optional<std::string_view>
core::Tokeniser::nextToken()
{
    if (!shiftPosition(true)) [[unlikely]]
    {
        return std::nullopt;
    }
    const auto start = m_cur_pos;
    shiftPosition(false);

    return m_str.substr(start, ++m_cur_pos - start - 1);
}

bool
core::Tokeniser::consume(char const a_ch)
{
    if (!shiftPosition(true)) [[unlikely]]
    {
        return false;
    }
    if (m_str[m_cur_pos] != a_ch) [[unlikely]]
    {
        return false;
    }
    ++m_cur_pos;
    return true;
}

std::optional<std::string_view>
core::Tokeniser::getline(char const a_ch)
{
    const auto start = m_cur_pos;
    while (m_str[m_cur_pos] != a_ch)
    {
        if (isFinished()) [[unlikely]]
        {
            return std::nullopt;
        }
        ++m_cur_pos;
    }
    return m_str.substr(start, ++m_cur_pos - start - 1);
}

bool
core::Tokeniser::isFinished() const
{
    return m_cur_pos >= m_str.size();
}

bool
core::Tokeniser::shiftPosition(bool const a_delimiter_switch)
{
    while (m_whitespaces.get(m_str[m_cur_pos]) == a_delimiter_switch)
    {
        if (isFinished()) [[unlikely]]
        {
            return false;
        }
        ++m_cur_pos;
    }
    return true;
}
