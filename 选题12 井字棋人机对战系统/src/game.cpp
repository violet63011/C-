#include "game.h"
#include <algorithm>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <vector>

using namespace std;

// ---------- 坐标与棋盘 ----------
string coord(int cell) {
    if (cell < 0 || cell >= 9) return "-";
    return {char('A' + cell % 3), char('1' + cell / 3)};
}

int locate(string s) {
    if (s.size() == 1 && s[0] >= '1' && s[0] <= '9') return s[0] - '1';
    if (s.size() != 2) return -1;
    if (s[0] >= 'a' && s[0] <= 'c') s[0] = char(s[0] - 'a' + 'A');
    if (s[0] < 'A' || s[0] > 'C' || s[1] < '1' || s[1] > '3') return -1;
    return (s[1] - '1') * 3 + (s[0] - 'A');
}

char Board::state() const {
    if (used < 5) return '.';  // 最早在第 5 手出现三连
    static const int lines[8][3] = {
        {0,1,2}, {3,4,5}, {6,7,8},  // 行
        {0,3,6}, {1,4,7}, {2,5,8},  // 列
        {0,4,8}, {2,4,6}            // 对角线
    };
    for (const auto& line : lines) {
        char piece = at(line[0]);
        if (piece && piece == at(line[1]) && piece == at(line[2])) return piece;
    }
    // 第九手也可能连线，检查完八条线才能判和。
    return used == 9 ? '=' : '.';
}

bool Board::put(int cell) {
    if (cell < 0 || cell >= 9 || at(cell) || state() != '.') return false;
    grid[cell / 3][cell % 3] = turn();
    ++used;
    return true;
}

void Board::undo(int cell) {
    grid[cell / 3][cell % 3] = 0;
    --used;
}

bool Board::replay(const string& moves) {
    *this = Board{};
    if (moves.size() % 2 || moves.size() > 18) return false;
    for (size_t i = 0; i < moves.size(); i += 2) {
        string token = moves.substr(i, 2);
        int cell = locate(token);
        if (coord(cell) != token || !put(cell)) return false;
    }
    return true;
}

// ---------- 两种电脑策略 ----------
int randomCell(const Board& board, mt19937& rng) {
    if (board.state() != '.') return -1;
    vector<int> available;
    for (int i = 0; i < 9; ++i)
        if (!board.at(i)) available.push_back(i);
    uniform_int_distribution<int> pick(0, int(available.size()) - 1);
    return available[pick(rng)];
}

Advice minimax(Board& board, bool prune, int alpha, int beta) {
    Advice best;
    char end = board.state();
    if (end != '.') {
        int weight = 9 - board.size() + 1;  // 末手获胜仍与和棋相差 1 分
        if (end == 'X') best.score = weight;
        if (end == 'O') best.score = -weight;
        return best;
    }

    bool maximize = board.turn() == 'X';
    best.score = maximize ? -10 : 10;
    // 先试中心，再试角和边。同分时保留先找到的走法。
    for (int cell : {4, 0, 2, 6, 8, 1, 3, 5, 7}) {
        if (!board.put(cell)) continue;
        Advice child = minimax(board, prune, alpha, beta);
        board.undo(cell);  // 必须在可能触发剪枝的 break 之前恢复
        best.nodes += child.nodes;
        if (maximize ? child.score > best.score : child.score < best.score) {
            best.move = cell;
            best.score = child.score;
        }
        if (!prune) continue;
        if (maximize) alpha = max(alpha, best.score);
        else beta = min(beta, best.score);
        if (alpha >= beta) break;
    }
    return best;
}

// ---------- 棋谱读写 ----------
int number(const string& text) {
    if (text.empty() || text.size() > 9) return -1;
    int value = 0;
    for (char c : text) {
        if (c < '0' || c > '9') return -1;
        value = value * 10 + (c - '0');
    }
    return value;
}

void cleanLine(string& line, int lineNo) {
    if (lineNo == 1 && line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
    if (!line.empty() && line.back() == '\r') line.pop_back();
}

string Match::result() const {
    if (end == '=') return "和棋";
    return end == player ? "玩家胜" : "电脑胜";
}

static bool parseMatch(const string& line, int& id, Match& match) {
    istringstream row(line);
    string idText, player, level, tag;
    if (!getline(row, idText, ',') || !getline(row, player, ',') ||
        !getline(row, level, ',') || !getline(row, tag, ',') || !getline(row, match.moves))
        return false;
    id = number(idText);
    if (id < 1 || (player != "X" && player != "O")) return false;
    match.player = player[0];
    match.level = number(level);
    match.tag = number(tag);
    if (match.level < 1 || match.level > 2 || match.tag < 0 || match.tag > 3) return false;
    Board board;
    if (!board.replay(match.moves)) return false;
    match.end = board.state();
    return match.end != '.';
}

static const string path = "matches.csv";

string Archive::load() {
    records.clear();
    readOnly = false;
    error_code error;
    if (!filesystem::exists(path, error) && !error)
        return "暂无棋谱。完成第一局后自动创建 matches.csv。\n";

    ifstream file(path, ios::binary);
    ostringstream report;
    string line;
    int lineNo = 0;
    while (getline(file, line)) {
        cleanLine(line, ++lineNo);
        if (line.empty()) continue;
        int id;
        Match match;
        if (!parseMatch(line, id, match) || records.count(id)) {
            report << "跳过第 " << lineNo << " 行，格式、棋谱或编号有误。\n";
            readOnly = true;
        } else records[id] = match;
    }
    // 仍可回放有效对局，但不允许把有问题的原文件覆盖掉。
    if (!file.eof() || file.bad()) readOnly = true;
    report << "已读取 " << records.size() << " 局。\n";
    if (readOnly) report << "存档异常，本次只读。请备份并检查 matches.csv 后重启。\n";
    return report.str();
}

bool Archive::store(int id, const Match& match) {
    if (readOnly || id < 1 || id > maxId) return false;
    // 新增对局和改标记共用同一条保存路径。写入失败时原记录不变。
    Matches updated = records;
    updated[id] = match;
    string temp = path + ".tmp";
    ofstream file(temp);
    if (!file) return false;
    for (const auto& [key, m] : updated)
        file << key << ',' << m.player << ',' << m.level << ',' << m.tag << ',' << m.moves << '\n';
    file.close();
    error_code error;
    if (file) filesystem::rename(temp, path, error);
    if (!file || error) {
        filesystem::remove(temp, error);
        return false;
    }
    records.swap(updated);
    return true;
}
