#pragma once
#include <string>

// 控制台和文件共用的文本处理。九位以内的非负整数不会溢出 int。
namespace text {
inline int number(const std::string& s) {
    if (s.empty() || s.size() > 9) return -1;
    int n = 0;
    for (char c : s) {
        if (c < '0' || c > '9') return -1;
        n = 10 * n + c - '0';
    }
    return n;
}

inline void removeBom(std::string& line) {
    if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
}
} // namespace text
