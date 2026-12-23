#include "detail/parser.hpp"
#include <algorithm>
#include <utility>

namespace core::struct_detail {

void Parser::skip() {
    auto n = rest.find_first_not_of(whitespace);
    rest.remove_prefix(std::min(n, rest.size()));
}

bool Parser::take(char c) {
    skip();
    if (!rest.starts_with(c)) return false;
    rest.remove_prefix(1);
    return true;
}

std::string_view Parser::token() {
    skip();
    auto word = rest.substr(0, rest.find_first_of(" \t\r\n\f\v[],:\""));
    rest.remove_prefix(word.size());
    return word;
}

// Only the first item selects the record syntax. A quoted string may
// be either a field name followed by ':' or the first positional value.
bool Parser::label(std::string& name) {
    skip();
    if (rest.starts_with('"')) {
        if (!read(name)) return false;
    } else {
        name = token();
    }
    return !name.empty() && take(':');
}

bool Parser::read(std::string& s) {
    if (!take('"')) return false;
    s.clear();
    while (!rest.empty()) {
        char c = rest.front();
        rest.remove_prefix(1);
        if (c == '"') return true;
        if (static_cast<unsigned char>(c) < 32) return false;
        if (c == '\\') {
            if (rest.empty()) return false;
            char code = rest.front();
            rest.remove_prefix(1);
            if (code == 'x') {
                if (rest.size() < 2) return false;
                unsigned byte{};
                auto end = rest.data() + 2;
                auto r = std::from_chars(rest.data(), end, byte, 16);
                if (r.ec != std::errc{} || r.ptr != end) return false;
                rest.remove_prefix(2);
                c = static_cast<char>(byte);
            } else {
                auto i = escapes.find(code);
                if (i == escapes.npos) return false;
                c = decoded[i];
            }
        }
        s += c;
    }
    return false;
}

bool Parser::read(bool& v) {
    auto s = token();
    v = s == "true";
    return v || s == "false";
}

Parser::Parser(std::string_view s) : rest(s) {}

} // namespace core::struct_detail
