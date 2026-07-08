#ifndef JSON_UTILS_HPP
#define JSON_UTILS_HPP

#include <string>

inline std::string escapeJson(const std::string& str) {
    std::string escaped;
    escaped.reserve(str.length() + 10);
    for (char c : str) {
        switch (c) {
            case '"':  escaped += "\\\""; break;
            case '\\': escaped += "\\\\"; break;
            case '\b': escaped += "\\b"; break;
            case '\f': escaped += "\\f"; break;
            case '\n': escaped += "\\n"; break;
            case '\r': escaped += "\\r"; break;
            case '\t': escaped += "\\t"; break;
            default:   escaped += c; break;
        }
    }
    return escaped;
}

#endif // JSON_UTILS_HPP
