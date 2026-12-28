#pragma once

#include "kernel/framework/logger/basic/include_me.hpp"
#include "kernel/utility/type/declaration/pair.hpp"

#include <array>
#include <fstream>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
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
        std::optional<T> result;
        parse(a_data, result);
        return result;
    }

private:
    template <class T>
        requires std::is_arithmetic_v<T>
    static bool parse(Tokeniser& a_data, T& a_res)
    {
        auto str       = a_data.nextToken(" \t\n\r`,");
        auto [ptr, ec] = std::from_chars(str.data(), str.end(), a_res);

        if (ec == std::errc::invalid_argument) [[unlikely]]
        {
            LOG_ERROR("Not a number: '%s'", str);
        }
        else if (ec == std::errc::result_out_of_range) [[unlikely]]
        {
            LOG_ERROR("Out of range: '%s'", str);
        }

        return ptr == str.end();
    }
    static inline bool parse(Tokeniser& a_data, std::string& a_res)
    {
        auto data = a_data.nextToken(" \t\n\r`,");
        a_res     = data;
        return true;
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, std::optional<T>& a_num)
    {
        a_num.emplace();
        return parse(a_file, *a_num);
    }

    template <typename T1, typename T2>
    static bool parse(Tokeniser& a_data, Pair<T1, T2>& a_pair)
    {
        return parse(a_data, a_pair.i) && parse(a_data, a_pair.j);
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, T& a_t)
    {
#define MEMBER_CHECK(field)                \
    if constexpr (requires { a_t.field; }) \
        if (parse(#field, a_t.field)) return

        MEMBER_CHECK(dimensions);
        MEMBER_CHECK(hitbox_offset);
        MEMBER_CHECK(animation);
        MEMBER_CHECK(name);
        MEMBER_CHECK(size);
        MEMBER_CHECK(color);
        MEMBER_CHECK(level);
        MEMBER_CHECK(texture);
        MEMBER_CHECK(text);
        MEMBER_CHECK(ndc);
        MEMBER_CHECK(coordinates);
        MEMBER_CHECK(flags);
        MEMBER_CHECK(type);

        THROW("Unexpected field name '%s'", key.c_str());
        return false;
    }

    template <typename KeyT, typename ValueT>
    static bool arrayParse(Tokeniser& a_data,
                           std::function<bool(Tokeniser&)> a_pars)
    {
        std::string_view cur = a_data.nextToken(" \t\n\r");
        if (cur != "[") [[unlikely]]
        {
            return false;
        }

        while ("]" != cur)
        {
            a_pars(a_data);
            cur = a_data.nextToken(" \t\n\r");
        }

        return true;
    }

    template <typename KeyT, typename ValueT>
    static bool parse(Tokeniser& a_data,
                      std::unordered_map<KeyT, ValueT>& a_map)
    {
        return arrayParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              KeyT key;
                              if (!read(a_file, key)) [[unlikely]]
                              {
                                  return false;
                              }

                              ValueT value;
                              if (!read(a_file, value)) [[unlikely]]
                              {
                                  return false;
                              }

                              a_map.emplace(std::move(key), std::move(value));
                              return true;
                          });
    }

    template <typename KeyT>
    static bool core::read(Tokeniser& a_data, std::unordered_set<KeyT>& a_set)
    {
        return arrayParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              KeyT key;
                              if (!read(a_file, key)) [[unlikely]]
                              {
                                  return false;
                              }

                              a_map.emplace(std::move(key));
                              return true;
                          });
    }

    template <typename ValueT, size_t ElementCount>
    static bool core::read(Tokeniser& a_data,
                           std::array<ValueT, ElementCount>& a_array)
    {
        size_t cnt = 0;
        auto res =
            arrayParse(a_data,
                       [&](Tokeniser& a_tok)
                       {
                           if (!read(a_file, a_array.at(cnt++))) [[unlikely]]
                           {
                               return false;
                           }
                           return true;
                       });
        return res && ElementCount == cnt;
    }

    template <typename ValueT>
    static bool core::read(Tokeniser& a_data, std::vector<ValueT>& a_vac)
    {
        return arrayParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              ValueT value;
                              if (!read(a_file, a_vac.emplace_back()))
                                  [[unlikely]]
                              {
                                  return false;
                              }
                          });
    }
};

} // namespace core
