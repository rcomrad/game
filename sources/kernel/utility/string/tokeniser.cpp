#include "tokeniser.hpp"

namespace core
{

Tokeniser::Tokeniser(std::string_view a_str) : m_str(a_str)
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

std::optional<bool>
Tokeniser::readBool()
{
    advance();
    if (m_str.starts_with("true"))
    {
        m_str.remove_prefix(4);
        return true;
    }
    if (m_str.starts_with("false"))
    {
        m_str.remove_prefix(5);
        return false;
    }
    return std::nullopt;
}

std::optional<std::string_view>
Tokeniser::readIdentifier()
{
    advance();
    for (std::size_t i = 0; i < m_str.size(); ++i)
    {
        if (BOUNDARIES.get(m_str[i]))
        {
            if (':' == m_str[i] && i > 0)
            {
                auto const name = m_str.substr(0, i);
                m_str.remove_prefix(i + 1);
                return name;
            }
            return std::nullopt;
        }
    }
    return std::nullopt;
}

std::optional<std::string_view>
Tokeniser::readString()
{
    advance();
    if (!m_str.starts_with('`'))
    {
        return std::nullopt;
    }

    auto const end = m_str.find('`', 1);
    if (std::string_view::npos == end)
    {
        return std::nullopt;
    }

    auto const value = m_str.substr(1, end - 1);
    m_str.remove_prefix(end + 1);
    return value;
}

bool
Tokeniser::consume(char a_ch)
{
    if (!m_str.starts_with(a_ch))
    {
        return false;
    }
    m_str.remove_prefix(1);
    return true;
}

bool
Tokeniser::isFinished() const
{
    return "\n" == m_str || "\n\r" == m_str;
}

} // namespace core
