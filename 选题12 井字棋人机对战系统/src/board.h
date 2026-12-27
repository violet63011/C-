#pragma once
#include <string>

// 对外接受 A1 到 C3，或 1 到 9。内部按行使用 0 到 8。
std::string coord(int k);
int locate(std::string s);  // 不能识别时返回 -1

class Board {
public:
    char get(int k) const { return grid[k / 3][k % 3]; } // 已知合法的格号
    int size() const { return used; }
    char turn() const { return used % 2 ? 'O' : 'X'; }

    // '.' 未结束，'=' 和棋，'X' 和 'O' 表示胜者。
    char state() const;
    bool put(int k);  // 检查边界、占用和终局，失败时棋盘不变
    void undo(int k); // 搜索回溯时只能撤回本层刚下的棋子
    int key() const;  // 按布局去重的三进制编码

private:
    char grid[3][3]{};
    int used = 0;
};

// 把坐标串逐手还原到空棋盘，拒绝非法手顺。
bool decode(const std::string& moves, Board& b);
