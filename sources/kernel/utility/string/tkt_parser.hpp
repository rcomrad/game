#pragma once

#include <array>
#include <cstddef>
#include <optional>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "tokeniser.hpp"

namespace core
{

class TKTParser
{
public:
    TKTParser() = delete;

    template <typename T>
    static std::optional<T> operator()(std::string_view const a_data)
    {
        Tokeniser tokeniser(a_data);
        std::optional<T> result(std::in_place);
        if (!parse(tokeniser, *result) || !tokeniser.isFinished()) [[unlikely]]
        {
            return std::nullopt;
        }
        return result;
    }

private:
    template <typename T>
    static bool parse(Tokeniser& a_data, T& a_value)
        requires requires { a_data.readData(a_value); }
    {
        return a_data.readData(a_value);
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, std::optional<T>& a_value)
    {
        return parse(a_data, a_value.emplace());
    }

    static bool blockParse(Tokeniser& a_data,
                           char const a_begin,
                           char const a_end,
                           auto const& a_read)
    {
        if (!a_data.consumeWithSpace(a_begin)) [[unlikely]]
        {
            return false;
        }

        do
        {
            if (!a_read()) [[unlikely]]
            {
                return false;
            }
        } while (a_data.consumeExact(','));

        return a_data.consumeWithSpace(a_end);
    }

    template <typename T>
        requires requires(T const& a_pair) {
            a_pair.first;
            a_pair.second;
        }
    static bool parse(Tokeniser& a_data, T& a_pair)
    {
        std::size_t count      = 0;
        auto const readElement = [&]
        {
            switch (count++)
            {
                case 0:
                    return parse(a_data, a_pair.first);
                case 1:
                    return parse(a_data, a_pair.second);
                default:
                    [[unlikely]] return false;
            }
        };
        return blockParse(a_data, '{', '}', readElement) && 2 == count;
    }

    template <typename T>
        requires requires {
            typename T::key_type;
            typename T::mapped_type;
        }
    static bool parse(Tokeniser& a_data, T& a_map)
    {
        auto const readEntry = [&]
        {
            std::pair<typename T::key_type, typename T::mapped_type> entry;
            return parse(a_data, entry) &&
                   a_map.emplace(std::move(entry)).second;
        };
        return blockParse(a_data, '[', ']', readEntry);
    }

    template <typename T>
        requires std::is_same_v<typename T::key_type, typename T::value_type>
    static bool parse(Tokeniser& a_data, T& a_set)
    {
        auto const readKey = [&]
        {
            typename T::key_type key{};
            return parse(a_data, key) && a_set.emplace(std::move(key)).second;
        };
        return blockParse(a_data, '[', ']', readKey);
    }

    template <typename T, std::size_t N>
    static bool parse(Tokeniser& a_data, std::array<T, N>& a_array)
    {
        std::size_t count      = 0;
        auto const readElement = [&]
        { return count < N && parse(a_data, a_array[count++]); };
        return blockParse(a_data, '[', ']', readElement) && N == count;
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, std::vector<T>& a_values)
    {
        auto const readValue = [&]
        { return parse(a_data, a_values.emplace_back()); };
        return blockParse(a_data, '[', ']', readValue);
    }

    static bool parse(Tokeniser& a_data, std::vector<bool>::reference a_value)
    {
        bool value;
        if (!parse(a_data, value)) [[unlikely]]
        {
            return false;
        }
        a_value = value;
        return true;
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, T& a_object)
    {
        auto const readField = [&]
        {
            auto const name = a_data.readIdentifier();
            if (!name) [[unlikely]]
            {
                return false;
            }

#define TKT_MEMBER(field)                         \
    if constexpr (requires { a_object.field; })   \
    {                                             \
        if (#field == *name)                      \
        {                                         \
            return parse(a_data, a_object.field); \
        }                                         \
    }

            TKT_MEMBER(dimensions)
            TKT_MEMBER(hitbox_offset)
            TKT_MEMBER(animation)
            TKT_MEMBER(name)
            TKT_MEMBER(size)
            TKT_MEMBER(color)
            TKT_MEMBER(level)
            TKT_MEMBER(texture)
            TKT_MEMBER(text)
            TKT_MEMBER(ndc)
            TKT_MEMBER(coordinates)
            TKT_MEMBER(flags)
            TKT_MEMBER(type)
#undef TKT_MEMBER

            [[unlikely]] return false;
        };
        return blockParse(a_data, '{', '}', readField);
    }
};

} // namespace core
