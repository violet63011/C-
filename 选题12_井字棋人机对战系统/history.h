#pragma once
#include "game.h"
#include <filesystem>
#include <fstream>
#include <map>
#include <sstream>

// 只保存手顺，不重复保存棋盘或胜负。读取时从空棋盘重建。
struct Record {
    char human = 'X';
    char mode = 'S'; // R 随机，S 搜索
    std::string moves;
    bool star = false;
    char result = '-'; // 由棋谱推导，仅在内存中使用

    bool validate() {
        if ((human != 'X' && human != 'O') || (mode != 'S' && mode != 'R')
            || moves.size() < 5 || moves.size() > 9) return false;
        Board b;
        for (char c : moves)
            if (!b.play(c - '0')) return false;
        result = b.result();
        return result != '-';
    }
};

inline bool parseRecord(const std::string& line, int& id, Record& r) {
    std::istringstream in(line);
    std::string player, strategy, mark, extra;
    if (!(in >> id >> player >> strategy >> r.moves >> mark) || (in >> extra))
        return false;
    if (id < 1 || id > 999999999 || player.size() != 1 || strategy.size() != 1
        || (mark != "0" && mark != "1")) return false;
    r.human = player[0];
    r.mode = strategy[0];
    r.star = mark == "1";
    return r.validate();
}

class History {
    std::map<int, Record> data;
    bool writable = true;

    // 同目录写临时文件，关闭成功后再替换原文件。
    bool save() const {
        if (!writable) return false;
        std::ofstream out("games.txt.tmp");
        if (!out) return false;
        for (const auto& [id, r] : data)
            out << id << ' ' << r.human << ' ' << r.mode << ' '
                << r.moves << ' ' << r.star << '\n';
        out.close();
        if (!out) return false;
        std::error_code ec;
        std::filesystem::rename("games.txt.tmp", "games.txt", ec);
        return !ec;
    }

public:
    const std::map<int, Record>& records() const { return data; }

    std::string load() {
        data.clear();
        writable = true;
        std::error_code ec;
        if (!std::filesystem::exists("games.txt", ec) && !ec)
            return "暂无存档，首局结束后将自动创建 games.txt。";
        std::ifstream in("games.txt");
        int bad = 0;
        std::string line;
        while (std::getline(in, line)) {
            if (line.find_first_not_of(" \t\r") == std::string::npos) continue;
            int id;
            Record r;
            if (!parseRecord(line, id, r) || !data.emplace(id, r).second) ++bad;
        }
        if (!in.eof() || in.bad() || bad) {
            writable = false;
            return "存档读取异常，跳过无效或重复记录 " + std::to_string(bad)
                + " 条。为保护原文件，本次只读，请检查 games.txt 后重启。";
        }
        return "已加载 " + std::to_string(data.size()) + " 局。";
    }

    int add(Record r) {
        int id = data.empty() ? 1 : data.rbegin()->first + 1;
        if (!writable || id > 999999999 || !r.validate()) return 0;
        data.emplace(id, r);
        if (save()) return id;
        data.erase(id); // 保存失败时让内存与原文件保持一致
        return 0;
    }

    bool toggle(int id) {
        auto it = data.find(id);
        if (it == data.end()) return false;
        bool& flag = it->second.star;
        flag = !flag;
        if (save()) return true;
        flag = !flag;
        return false;
    }
};
