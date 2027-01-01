#pragma once

#include "kernel/utility/datastructs/ascii_box.hpp"

#include <charconv>
#include <memory>
#include <optional>
#include <string>
#include <string_view>
#include <type_traits>

namespace core
{

class Tokeniser
{
public:
    explicit Tokeniser(std::string_view const a_str);

    template <typename T>
        requires(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>)
    bool readData(T& a_value)
    {
        advance();
        if (m_str.empty()) [[unlikely]]
        {
            return false;
        }

        auto const [ptr, ec] =
            std::from_chars(std::to_address(m_str.begin()),
                            std::to_address(m_str.end()), a_value);
        if (std::errc{} != ec) [[unlikely]]
        {
            return false;
        }
        m_str.remove_prefix(ptr - m_str.data());
        return true;
    }

    bool readData(bool& a_value);
    bool readData(std::string& a_value);

    std::optional<std::string_view> readIdentifier();

    bool consumeExact(char const a_ch);
    bool consumeWithSpace(char const a_ch);
    bool isFinished() const;

private:
    static constexpr utils::ASCIIBox WHITESPACES{" \t\r\n"};
    static constexpr utils::ASCIIBox BOUNDARIES{" \t\r\n{}[],:"};

    std::string_view m_str;

    void advance();
};

} // namespace core
