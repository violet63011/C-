#pragma once
#include <algorithm>
#include <random>
#include <string>
#include <vector>

inline char other(char piece) { return piece == 'X' ? 'O' : 'X'; }

class Board {
    char cells[3][3]{};
    int count = 0;

public:
    char at(int pos) const { // 内部查询使用合法格号 1~9
        return cells[(pos - 1) / 3][(pos - 1) % 3];
    }

    // X/O 表示胜者，D 表示和棋，- 表示对局未结束。
    char result() const {
        static const int lines[8][3] = {
            {1,2,3}, {4,5,6}, {7,8,9}, {1,4,7},
            {2,5,8}, {3,6,9}, {1,5,9}, {3,5,7}
        };
        for (const auto& line : lines) {
            char c = at(line[0]);
            if (c && c == at(line[1]) && c == at(line[2])) return c;
        }
        // 第九手仍可能取胜，先检查连线再判满盘。
        return count == 9 ? 'D' : '-';
    }

    char turn() const { return count % 2 == 0 ? 'X' : 'O'; }

    bool play(int pos) {
        if (pos < 1 || pos > 9 || at(pos) || result() != '-') return false;
        cells[(pos - 1) / 3][(pos - 1) % 3] = turn();
        ++count;
        return true;
    }

    // 仅用于回溯，pos 必须是本层刚下的那一格。
    void undo(int pos) {
        cells[(pos - 1) / 3][(pos - 1) % 3] = 0;
        --count;
    }

    std::string layout() const {
        std::string s;
        for (int i = 1; i <= 9; ++i) s += at(i) ? at(i) : '.';
        return s;
    }
};

struct Decision {
    int pos = 0;       // 终局没有下一步
    int score = 0;
    int nodes = 0;     // 包括根节点与终局
};

class Search {
    char computer;
    bool pruning;
    int nodes = 0;

    int minimax(Board& b, int depth, int alpha, int beta, int& bestPos) {
        ++nodes;
        const char end = b.result();
        if (end == 'D') return 0;
        if (end != '-') return end == computer ? 10 - depth : depth - 10;

        const bool maximize = b.turn() == computer;
        int best = maximize ? -100 : 100;
        for (int i = 1; i <= 9; ++i) {
            if (!b.play(i)) continue;
            int childPos = 0;
            int score = minimax(b, depth + 1, alpha, beta, childPos);
            b.undo(i); // 比较、剪枝和返回之前恢复格子及手数

            // 只在严格更优时更新，同分保留最小格号。
            if ((maximize && score > best) || (!maximize && score < best)) {
                best = score;
                bestPos = i;
            }
            if (pruning) {
                if (maximize) alpha = std::max(alpha, best);
                else beta = std::min(beta, best);
                if (alpha >= beta) break;
            }
        }
        return best;
    }

public:
    explicit Search(bool usePruning = true) : computer('X'), pruning(usePruning) {}

    Decision choose(Board& b) {
        computer = b.turn(); // 根节点的行棋方始终作为计算机
        nodes = 0;
        Decision answer;
        answer.score = minimax(b, 0, -100, 100, answer.pos);
        answer.nodes = nodes;
        return answer;
    }
};

inline int randomMove(const Board& b, std::mt19937& rng) {
    if (b.result() != '-') return 0;
    std::vector<int> freeCells;
    for (int i = 1; i <= 9; ++i)
        if (!b.at(i)) freeCells.push_back(i);
    std::uniform_int_distribution<int> pick(0, static_cast<int>(freeCells.size()) - 1);
    return freeCells[pick(rng)];
}
