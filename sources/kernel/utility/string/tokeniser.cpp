#include "tokeniser.hpp"

namespace core
{

Tokeniser::Tokeniser(std::string_view const a_str) : m_str(a_str)
{
}

void
Tokeniser::advance()
{
    while (!m_str.empty() && WHITESPACES.get(m_str.front()))
    {
        m_str.remove_prefix(1);
    }
}

bool
Tokeniser::readData(bool& a_value)
{
    advance();
    if (m_str.starts_with("true"))
    {
        a_value = true;
        m_str.remove_prefix(4);
        return true;
    }
    if (m_str.starts_with("false"))
    {
        a_value = false;
        m_str.remove_prefix(5);
        return true;
    }
    [[unlikely]] return false;
}

bool
Tokeniser::readData(std::string& a_value)
{
    advance();
    if (!m_str.starts_with('`')) [[unlikely]]
    {
        return false;
    }

    auto const end = m_str.find('`', 1);
    if (std::string_view::npos == end) [[unlikely]]
    {
        return false;
    }

    a_value.assign(m_str, 1, end - 1);
    m_str.remove_prefix(end + 1);
    return true;
}

std::optional<std::string_view>
Tokeniser::readIdentifier()
{
    advance();
    for (std::size_t i = 0; i < m_str.size(); ++i)
    {
        if (BOUNDARIES.get(m_str[i]))
        {
            if (':' == m_str[i] && i > 0) [[likely]]
            {
                auto const name = m_str.substr(0, i);
                m_str.remove_prefix(i + 1);
                return name;
            }
            return std::nullopt;
        }
    }
    [[unlikely]] return std::nullopt;
}

bool
Tokeniser::consumeExact(char const a_ch)
{
    if (!m_str.starts_with(a_ch)) [[unlikely]]
    {
        return false;
    }
    m_str.remove_prefix(1);
    return true;
}

bool
Tokeniser::consumeWithSpace(char const a_ch)
{
    advance();
    return consumeExact(a_ch);
}

bool
Tokeniser::isFinished() const
{
    return "\n" == m_str || "\n\r" == m_str;
}

} // namespace core
