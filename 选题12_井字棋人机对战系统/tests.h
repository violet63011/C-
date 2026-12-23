#pragma once
#include "history.h"
#include <iostream>
#include <set>

namespace tests {
using namespace std;

inline bool runCases() {
    ifstream file("cases.txt");
    if (!file) {
        cout << "无法读取 cases.txt，请在工程目录运行。\n";
        return false;
    }
    string line;
    int total = 0, passed = 0;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        ++total;
        istringstream row(line);
        string name, moves, extra;
        char expected;
        int best;
        if (!(row >> name >> moves >> expected >> best) || (row >> extra)) {
            cout << "测试行格式错误 " << line << '\n';
            continue;
        }
        Board b;
        bool legal = true;
        if (moves != "-") {
            for (char c : moves) {
                if (!b.play(c - '0')) { legal = false; break; }
            }
        }
        char actual = legal ? b.result() : '!';
        int pos = legal ? Search().choose(b).pos : 0;
        bool ok = actual == expected && pos == best;
        if (ok) ++passed;
        cout << (ok ? "[通过] " : "[失败] ") << name << "  状态 " << actual
             << "  落点 " << pos << '\n';
    }
    cout << "文件用例 " << passed << "/" << total << '\n';
    return total > 0 && passed == total && !file.bad();
}

// 以布局去重，对每个可继续下的局面各执行一次完整搜索和剪枝搜索。
struct Comparison {
    set<string> seen;
    int checked = 0, errors = 0;
    mt19937 rng{2026};

    void visit(Board b) {
        string key = b.layout();
        if (!seen.insert(key).second || b.result() != '-') return;
        ++checked;
        Board copy = b;
        Decision full = Search(false).choose(copy);
        bool restored = copy.layout() == key && copy.turn() == b.turn();
        copy = b;
        Decision cut = Search(true).choose(copy);
        Board randomBoard = b, bestBoard = b;
        if (!restored || copy.layout() != key || copy.turn() != b.turn()
            || full.pos != cut.pos || full.score != cut.score || cut.nodes > full.nodes
            || !bestBoard.play(cut.pos) || !randomBoard.play(randomMove(b, rng))) ++errors;
        if (checked == 1)
            cout << "空盘节点数  完整 " << full.nodes << "  剪枝 " << cut.nodes
                 << "  落点 " << cut.pos << "  得分 " << cut.score << '\n';
        for (int i = 1; i <= 9; ++i) {
            Board next = b;
            if (next.play(i)) visit(next);
        }
    }
};

// 此处不去重。电脑按实际策略走一步，玩家遍历全部合法选择。
struct Outcomes {
    int wins = 0, draws = 0, losses = 0;
    void visit(Board b, char computer) {
        char end = b.result();
        if (end != '-') {
            if (end == 'D') ++draws;
            else if (end == computer) ++wins;
            else ++losses;
        } else if (b.turn() == computer) {
            int i = Search().choose(b).pos;
            if (b.play(i)) visit(b, computer);
            else ++losses;
        } else {
            for (int i = 1; i <= 9; ++i) {
                Board next = b;
                if (next.play(i)) visit(next, computer);
            }
        }
    }
};

inline bool run() {
    bool ok = runCases();
    Comparison comparison;
    comparison.visit(Board{});
    cout << "可达布局 " << comparison.seen.size() << "  非终局 " << comparison.checked
         << "  对照异常 " << comparison.errors << '\n';
    ok = ok && comparison.seen.size() == 5478 && comparison.checked == 4520
         && comparison.errors == 0;
    for (char computer : {'X', 'O'}) {
        Outcomes paths;
        paths.visit(Board{}, computer);
        cout << "电脑执 " << computer << "  胜 " << paths.wins << "  和 " << paths.draws
             << "  负 " << paths.losses << '\n';
        if (paths.losses || !paths.draws) ok = false;
    }
    cout << (ok ? "全部测试通过。\n" : "测试未通过，请检查以上输出。\n");
    return ok;
}
} // namespace tests
