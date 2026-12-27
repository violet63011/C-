#include "ai.h"
#include <algorithm>
#include <array>

using namespace std;

namespace {
Advice searchTree(Board& b, bool prune, int alpha, int beta) {
    static const int order[] = {4, 0, 2, 6, 8, 1, 3, 5, 7}; // 中心、角、边
    Advice ans;
    char end = b.state();
    if (end != '.') {
        // 越早连线，分数的绝对值越大。末手取胜的分数也与和棋不同。
        int weight = (9 - b.size()) + 1;
        if (end == 'X') ans.value = weight;
        if (end == 'O') ans.value = -weight;
        return ans;
    }

    bool isX = b.turn() == 'X';
    ans.value = isX ? -10 : 10;
    for (int k : order) {
        if (!b.put(k)) continue;
        Advice child = searchTree(b, prune, alpha, beta);
        b.undo(k);  // 包括将要剪枝的分支，也必须先还原棋盘
        ans.nodes += child.nodes;
        // 同分时保留固定次序中的第一手，保证剪枝前后落点可比。
        if (isX ? child.value > ans.value : child.value < ans.value) {
            ans.move = k;
            ans.value = child.value;
        }
        if (!prune) continue;
        if (isX) alpha = max(alpha, ans.value);
        else beta = min(beta, ans.value);
        if (alpha >= beta) break;
    }
    return ans;
}
} // namespace

Advice minimax(Board& board, bool prune) {
    // 每次从根节点独立开始，初始上下界覆盖全部终局分值。
    return searchTree(board, prune, -10, 10);
}

int randomCell(const Board& b, mt19937& gen) {
    if (b.state() != '.') return -1;
    array<int, 9> candidates{};
    int n = 0;
    for (int k = 0; k < 9; ++k)
        if (!b.get(k)) candidates[n++] = k;
    return candidates[uniform_int_distribution<int>(0, n - 1)(gen)];
}
