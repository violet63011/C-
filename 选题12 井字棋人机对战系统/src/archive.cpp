#include "archive.h"
#include "board.h"
#include "text.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <set>
#include <sstream>
#include <system_error>

using namespace std;

string Match::result() const {
    if (end == '=') return "和棋";
    return end == player ? "玩家胜" : "电脑胜";
}

namespace {
bool parse(const string& line, Match& m) {
    istringstream input(line);
    string id, player, level, tag;
    if (!getline(input, id, ',') || !getline(input, player, ',') ||
        !getline(input, level, ',') || !getline(input, tag, ',') ||
        !getline(input, m.moves)) return false;
    m.id = text::number(id);
    m.level = text::number(level);
    m.tag = text::number(tag);
    if (m.id < 1 || (player != "X" && player != "O") ||
        m.level < 1 || m.level > 2 || m.tag < 0 || m.tag > 3) return false;
    m.player = player[0];
    Board b;
    if (!decode(m.moves, b) || b.state() == '.') return false;
    m.end = b.state();
    return true;
}
} // namespace

// 先完整写入同一目录的临时文件，再替换旧存档。
bool Archive::save() const {
    string tmp = path + ".tmp";
    ofstream file(tmp);
    if (!file) return false;
    for (const auto& m : rows)
        file << m.id << ',' << m.player << ',' << m.level << ',' << m.tag
             << ',' << m.moves << '\n';
    file.close();
    error_code ec;
    if (file) {
        filesystem::rename(tmp, path, ec);
        if (!ec) return true;
    }
    filesystem::remove(tmp, ec);
    return false;
}

LoadReport Archive::load() {
    rows.clear();
    nextId = 1;
    readOnly = false;
    LoadReport report;
    error_code ec;
    if (!filesystem::exists(path, ec) && !ec) {
        report.missing = true;
        return report;
    }

    // 二进制读取后自行处理行尾，避免 Windows 把控制字符当作文件结束。
    ifstream file(path, ios::binary);
    string line;
    set<int> ids;
    int lineNo = 0;
    while (getline(file, line)) {
        if (++lineNo == 1) text::removeBom(line);
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        Match m;
        if (!parse(line, m) || !ids.insert(m.id).second) {
            report.badLines.push_back(lineNo);
            continue;
        }
        rows.push_back(m);
        nextId = max(nextId, m.id + 1);
    }
    // 保留有效的棋谱供查询，阻止下一次写入覆盖坏行。
    readOnly = !report.badLines.empty() || !file.eof() || file.bad();
    return report;
}

int Archive::add(Match m) {
    if (readOnly || full()) return 0;
    m.id = nextId;
    rows.push_back(m);
    if (!save()) {
        rows.pop_back();
        return 0;
    }
    ++nextId;
    return m.id;
}

bool Archive::changeTag(int id, int tag) {
    if (readOnly || tag < 0 || tag > 3) return false;
    for (auto& m : rows) {
        if (m.id != id) continue;
        int old = m.tag;
        m.tag = tag;
        if (save()) return true;
        m.tag = old;
        return false;
    }
    return false;
}
