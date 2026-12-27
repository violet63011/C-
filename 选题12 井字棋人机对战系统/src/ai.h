#pragma once
#include "board.h"
#include <random>

// 评分始终以 X 为正方。终局没有下一手，move 保留 -1。
struct Advice {
    int move = -1;
    int value = 0;
    int nodes = 1;  // 当前调用本身也计入访问量
};

// 默认使用 Alpha-Beta 剪枝，传 false 得到完整搜索结果用于对照。
Advice minimax(Board& board, bool prune = true);
int randomCell(const Board& board, std::mt19937& gen);
