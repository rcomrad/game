#pragma once

#include "kernel/utility/datastructs/ascii_box.hpp"

#include <charconv>
#include <memory>
#include <optional>
#include <string_view>
#include <type_traits>

namespace core
{

class Tokeniser
{
public:
    explicit Tokeniser(std::string_view a_str);

    template <typename T>
        requires(std::is_arithmetic_v<T> && !std::is_same_v<T, bool>)
    std::optional<T> readNumber()
    {
        advance();
        if (m_str.empty())
        {
            return std::nullopt;
        }

        T value;
        auto const [ptr, ec] =
            std::from_chars(std::to_address(m_str.begin()),
                            std::to_address(m_str.end()), value);
        if (std::errc{} != ec)
        {
            return std::nullopt;
        }
        m_str.remove_prefix(ptr - m_str.data());
        return value;
    }

    std::optional<bool> readBool();
    std::optional<std::string_view> readIdentifier();
    std::optional<std::string_view> readString();

    bool consume(char a_ch);
    bool isFinished() const;

private:
    static constexpr utils::ASCIIBox WHITESPACES{" \t\r\n"};
    static constexpr utils::ASCIIBox BOUNDARIES{" \t\r\n{}[],:"};

    std::string_view m_str;

    void advance();
};

} // namespace core
