#pragma once

#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <optional>
#include <string>
#include <unordered_set>
#include <utility>
#include "struct_fields.hpp"
#include "detail/syntax.hpp"

namespace core::struct_detail {

class Parser {
    std::string_view rest;
    unsigned depth = 0;

    void skip();

    bool take(char c);

    std::string_view token();

    bool label(std::string& name);

    bool items(auto next) {
        if (depth >= depth_limit || !take('[')) return false;
        if (take(']')) return true;
        ++depth;
        std::size_t index = 0;
        do {
            if (!next(index++)) return false;
        } while (take(','));
        --depth;
        return take(']');
    }

    bool read(std::string& s);

    bool read(bool& v);

    template<class T> requires std::is_arithmetic_v<T>
    bool read(T& v) {
        char *token = strtok(input, ",;");
        while (token != NULL) {
            printf("%s\n", token);
            token = strtok(NULL, ",;");
        }


        auto [ptr, ec] = std::from_chars(str.data(), str.data() + str.size(), result);
        
        if (ec == std::errc())
            std::cout << "Result: " << result << ", ptr -> " << std::quoted(ptr) << '\n';
        else if (ec == std::errc::invalid_argument)
            std::cout << "This is not a number.\n";
        else if (ec == std::errc::result_out_of_range)
            std::cout << "This number is larger than an int.\n";




        auto s = token();
        if (s.empty()) return false;
        auto end = s.data() + s.size();
        auto r = std::from_chars(s.data(), end, v);
        if (r.ec != std::errc{} || r.ptr != end) return false;
        if constexpr (std::floating_point<T>) return std::isfinite(v);
        return true;
    }

    template<class T>
    bool read(std::optional<T>& v) {
        auto saved = rest;
        if (token() == "null") {
            v.reset();
            return true;
        }
        rest = saved;
        if constexpr (optional_type<T>) {
            std::array<T, 1> wrapped{};
            if (!read(wrapped)) return false;
            v.emplace(std::move(wrapped[0]));
            return true;
        } else {
            return read(v.emplace());
        }
    }

    template<class T, std::size_t N>
    bool read(std::array<T, N>& a) {
        std::size_t count = 0;
        return items([&](auto i) {
            return i < N && read(a[count++]);
        }) && count == N;
    }

    bool pair(auto& a, auto& b) {
        std::size_t count = 0;
        return items([&](auto i) {
            ++count;
            return i == 0 ? read(a) : i == 1 && read(b);
        }) && count == 2;
    }

    template<class A, class B>
    bool read(std::pair<A, B>& p) { return pair(p.first, p.second); }

    template<IJ T>
    bool read(T& p) { return pair(p.i, p.j); }

    template<Map T>
    bool read(T& m) {
        m.clear();
        return items([&](auto) {
            typename T::key_type key{};
            typename T::mapped_type value{};
            return read(key) && take(':') && read(value)
                && m.emplace(std::move(key), std::move(value)).second;
        });
    }

    template<class T> requires (Sequence<T> || Set<T>)
    bool read(T& v) {
        v.clear();
        return items([&](auto) {
            typename T::value_type value{};
            if (!read(value)) return false;
            if constexpr (Set<T>) return v.emplace(std::move(value)).second;
            else {
                v.push_back(std::move(value));
                return true;
            }
        });
    }

    template<class T>
    bool read(T& obj) {
        // A nested record can have nontrivial defaults in its parent.
        bool named = true;
        std::unordered_set<std::string> seen;
        std::size_t count = 0, total = 0;
        bool ok = items([&](auto i) {
            std::string key;
            if (i == 0) {
                auto saved = rest;
                named = label(key);
                if (!named) rest = saved;
            } else if (named && !label(key)) return false;
            if (named && !seen.insert(key).second) return false;

            bool matched = false;
            total = 0;
            fields(obj, [&](std::string_view name, auto& field) {
                if (named ? name == key : total == i) matched = read(field);
                ++total;
            });
            ++count;
            return matched;
        });
        return ok && (named || count == total);
    }

public:
    explicit Parser(std::string_view s);

    template<class T>
    std::optional<T> parse() {
        std::optional<T> result(std::in_place);
        if (!read(*result)) return std::nullopt;
        skip();
        if (!rest.empty()) return std::nullopt;
        return result;
    }
};

} // namespace core::struct_detail
