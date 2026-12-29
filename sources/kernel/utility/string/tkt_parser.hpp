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
        std::optional<T> result(std::in_place);
        if (parse(a_data, *result) || !tokeniser.isFinished()) [[unlikely]]
        {
            return std::nullopt;
        }
        return result;
    }

private:
    template <class T>
        requires std::is_arithmetic_v<T>
    static bool parse(Tokeniser& a_data, T& a_res)
    {
        auto data = a_data.nextToken();
        if (!data.has_value()) [[unlikely]]
        {
            return false;
        }
        auto [ptr, ec] = std::from_chars(data->begin(), data->end(), a_res);

        if (ec == std::errc::invalid_argument) [[unlikely]]
        {
            LOG_ERROR("Not a number: '%s'", *data);
        }
        else if (ec == std::errc::result_out_of_range) [[unlikely]]
        {
            LOG_ERROR("Out of range: '%s'", *data);
        }

        return ptr == data->end();
    }
    static inline bool parse(Tokeniser& a_data, std::string& a_res)
    {
        auto has_beg = a_data.consume('`');
        if (!has_beg) [[unlikely]]
        {
            return false;
        }
        data = a_data.getLine("`");
        if (!data.has_value()) [[unlikely]]
        {
            return false;
        }
        a_res = *data;
        return true;
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, std::optional<T>& a_num)
    {
        a_num.emplace();
        return parse(a_file, *a_num);
    }

    template <typename KeyT, typename ValueT>
    static bool blockParse(Tokeniser& a_data,
                           std::function<bool(Tokeniser&)> a_pars,
                           char const a_beg,
                           char const a_end)
    {
        if (!a_data.consume(a_beg)) [[unlikely]]
        {
            return false;
        }

        while (a_data.consume(',', WHITESPACES))
        {
            if (!a_pars(a_data)) [[unlikely]]
            {
                return false;
            }
        }

        return a_data.consume(a_end);
    }

    template <typename T>
    concept PairLike = requires(T a_pair) {
        a_pair.first;
        a_pair.second;
    };

    template <typename T1,
              typename T2,
              template <typename, typename> class PairType>
        requires PairLike<PairType<T1, T2>>
    static bool parse(Tokeniser& a_data, PairType<T1, T2>& a_pair)
    {
        uint8_t flag = 0;
        return blockParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              if (0 == flag)
                              {
                                  if (!read(a_tok, a_pair.first)) [[unlikely]]
                                  {
                                      return false;
                                  }
                              }
                              else if (1 == flag)
                              {
                                  if (!read(a_tok, a_pair.second)) [[unlikely]]
                                  {
                                      return false;
                                  }
                              }
                              return ++flag < 3;
                          });
    }

    template <typename T>
    static bool parse(Tokeniser& a_data, T& a_t)
    {

#define MEMBER_CHECK(field)                  \
    if constexpr (requires { a_t.field; })   \
        if (#field == name)                  \
        {                                    \
            return parse(a_data, a_t.field); \
        }

        return blockParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              auto name = a_data.nextToken();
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
                              return false;
                          });
    }

    template <typename KeyT, typename ValueT>
    static bool parse(Tokeniser& a_data,
                      std::unordered_map<KeyT, ValueT>& a_map)
    {
        return blockParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              std::pair<KeyT, ValueT> record;
                              auto result = read(a_tok, record);
                              a_map.emplace(std::move(record));
                              return result;
                          });
    }

    template <typename KeyT>
    static bool core::read(Tokeniser& a_data, std::unordered_set<KeyT>& a_set)
    {
        return arrayParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              KeyT key;
                              auto result = read(a_tok, key);
                              a_map.emplace(std::move(key));
                              return result;
                          });
    }

    template <typename ValueT, size_t ElementCount>
    static bool core::read(Tokeniser& a_data,
                           std::array<ValueT, ElementCount>& a_array)
    {
        size_t cnt = 0;
        auto res   = arrayParse(a_data, [&](Tokeniser& a_tok)
                                { return read(a_tok, a_array.at(cnt++)); });
        return res && ElementCount == cnt;
    }

    template <typename ValueT>
    static bool core::read(Tokeniser& a_data, std::vector<ValueT>& a_vac)
    {
        return arrayParse(a_data,
                          [&](Tokeniser& a_tok)
                          {
                              ValueT value;
                                  return read(a_tok, a_vac.emplace_back();
                          });
    }
};

} // namespace core
