#pragma once
#include <map>
#include <random>
#include <string>

// 棋盘按行编号 0~8。玩家可输入 B2 或 5，存档统一写成 B2。
std::string coord(int cell);
int locate(std::string input);  // 无效坐标返回 -1

class Board {
public:
    char at(int cell) const { return grid[cell / 3][cell % 3]; }
    char turn() const { return used % 2 == 0 ? 'X' : 'O'; }
    int size() const { return used; }
    char state() const;      // '.' 进行中，'=' 和棋，'X' 或 'O' 获胜
    bool put(int cell);      // 非法落子不改变棋盘
    void undo(int cell);     // 只撤销本层搜索刚放下的棋子
    bool replay(const std::string& moves);

private:
    char grid[3][3]{};       // 0 表示空格
    int used = 0;
};

struct Advice {
    int move = -1;           // 终局没有下一手
    int score = 0;           // 始终按 X 的视角评分
    int nodes = 1;           // 包括当前节点
};

Advice minimax(Board& board, bool prune = true, int alpha = -10, int beta = 10);
int randomCell(const Board& board, std::mt19937& rng);
bool runChecks();

// 对局编号是 map 的键。胜负由棋谱重算，不单独写入文件。
struct Match {
    char player = 'X';
    int level = 2;           // 1 随机，2 搜索
    int tag = 0;             // 0 未标注，1 待复盘，2 已复盘，3 收藏
    std::string moves;
    char end = '.';
    std::string result() const;
};

constexpr int maxId = 999999999;
using Matches = std::map<int, Match>;

class Archive {
public:
    std::string load();      // 返回加载结果和异常行号
    const Matches& list() const { return records; }
    bool isReadOnly() const { return readOnly; }
    int nextId() const { return records.empty() ? 1 : records.rbegin()->first + 1; }
    bool store(int id, const Match& match);  // 写盘成功后才更新内存

private:
    Matches records;
    bool readOnly = false;
};

// 菜单和文件共用的输入校验。
int number(const std::string& text);
void cleanLine(std::string& line, int lineNo);
