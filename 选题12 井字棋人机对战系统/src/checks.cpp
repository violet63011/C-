#include "checks.h"
#include "ai.h"
#include "board.h"
#include "text.h"
#include <fstream>
#include <iostream>
#include <random>
#include <set>
#include <sstream>
#include <string>

using namespace std;

namespace checks {
namespace {
string status(char c) {
    if (c == '.') return "PLAY";
    if (c == '=') return "DRAW";
    return string(1, c);
}

// 保留实验用的 26 组原始棋谱，使源码可以独立运行测试。
// 如有 positions.txt，优先使用文件，便于追加或修改测试用例。
constexpr char builtInCases[] = R"cases(# name              moves                  state  best value
start               -                      PLAY   B2   0
corner              A1                     PLAY   B2   0
center              B2                     PLAY   A1   0
x_finish            A1A2C1C2               PLAY   B1   5
o_finish            A1B2C3A2B1             PLAY   C2   -4
o_must_block        A1B2B1                 PLAY   C1   0
x_must_block        A1B2C3B1               PLAY   B3   0
fork_choice         B2A1B1B3               PLAY   A3   0
force_fork          B2A1B1B3C1             PLAY   A3   -2
two_threats         B2A1B1B3C1A3           PLAY   C3   -2
column_win          B2A1B1B3C1A3C3A2       O      -    -2
row_win             B2A1B1B3C1A3A2C3       O      -    -2
main_diagonal       A1B1B2A2C3             X      -    5
back_diagonal       C1A1B2B1A3             X      -    5
one_left            B2A1B1B3A3C1C3A2       PLAY   C2   0
draw                B2A1B1B3A3C1C3A2C2     DRAW   -    0
ninth_double        A1B1C1A2A3C2C3B3B2     X      -    1
full_no_move        A1B2C3B1B3A3C1C2A2     DRAW   -    0
duplicate           C2C2                   BAD    -    -
over_column         D1                     BAD    -    -
over_row            B4                     BAD    -    -
zero_row            A0                     BAD    -    -
missing_row         B2A                    BAD    -    -
after_win           C1A1B2B1A3C3           BAD    -    -
bad_symbol          A1?2                   BAD    -    -
after_full          B2A1B1B3A3C1C3A2C2A1   BAD    -    -)cases";

bool cases() {
    ifstream file("positions.txt", ios::binary);
    istringstream embedded(builtInCases);
    istream& input = file.is_open() ? static_cast<istream&>(file)
                                   : static_cast<istream&>(embedded);
    cout << (file.is_open() ? "读取 positions.txt。\n" : "使用内置测试用例。\n");
    string line;
    set<string> names;
    int total = 0, passed = 0, lineNo = 0;
    while (getline(input, line)) {
        if (++lineNo == 1) text::removeBom(line);
        istringstream row(line);
        string name, moves, state, best, value, extra;
        if (!(row >> name) || name[0] == '#') continue;
        ++total;
        if (!(row >> moves >> state >> best >> value) || (row >> extra)
            || !names.insert(name).second) {
            cout << "第 " << lineNo << " 行列数有误或名称重复。\n";
            continue;
        }
        Board b;
        bool legal = decode(moves == "-" ? "" : moves, b);
        string actual = legal ? status(b.state()) : "BAD";
        Advice a;
        if (legal) a = minimax(b);
        string score = legal ? to_string(a.value) : "-";
        bool ok = actual == state && coord(a.move) == best && score == value;
        if (ok) ++passed;
        cout << (ok ? "[通过] " : "[失败] ") << name << "  " << actual
             << "  " << coord(a.move) << "  " << score;
        if (!ok) cout << "  预期 " << state << " " << best << " " << value;
        cout << '\n';
    }
    cout << "固定用例 " << passed << "/" << total << '\n';
    return total && passed == total && !input.bad();
}

struct Comparison {
    set<int> seen;
    int count = 0, errors = 0;
    long long complete = 0, reduced = 0;
    mt19937 rng{12};

    void walk(Board b) {
        int key = b.key(), n = b.size();
        if (!seen.insert(key).second || b.state() != '.') return;
        ++count;
        Board a = b, c = b;
        Advice all = minimax(a, false), cut = minimax(c, true);
        complete += all.nodes;
        reduced += cut.nodes;
        if (n == 0) {
            cout << "空盘  完整 " << all.nodes << "  剪枝 " << cut.nodes
                 << "  首选 " << coord(cut.move) << "  评分 " << cut.value << '\n';
            if (all.nodes != 549946 || cut.nodes <= 1 || cut.nodes >= all.nodes)
                ++errors;
        }
        Board test = b;
        if (a.key() != key || c.key() != key || a.size() != n || c.size() != n ||
            all.move != cut.move || all.value != cut.value || cut.nodes > all.nodes ||
            !test.put(cut.move) || !c.put(randomCell(b, rng))) ++errors;
        for (int k = 0; k < 9; ++k) {
            Board next = b;
            if (next.put(k)) walk(next);
        }
    }
};

// 玩家分支全部展开，电脑固定采用实战算法。不同手顺到达同一局面时分别计数。
struct Paths {
    int wins = 0, draws = 0, losses = 0;
    void walk(Board b, char computer) {
        char end = b.state();
        if (end != '.') {
            if (end == '=') ++draws;
            else if (end == computer) ++wins;
            else ++losses;
            return;
        }
        if (b.turn() == computer) {
            int k = minimax(b).move;
            if (b.put(k)) walk(b, computer);
            else ++losses;
            return;
        }
        for (int k = 0; k < 9; ++k) {
            Board next = b;
            if (next.put(k)) walk(next, computer);
        }
    }
};
} // namespace

bool run() {
    bool ok = cases();
    Comparison cmp;
    cmp.walk(Board{});
    cout << "可达布局 " << cmp.seen.size() << "  非终局 " << cmp.count
         << "  异常 " << cmp.errors << '\n'
         << "从各非终局分别搜索  完整 " << cmp.complete << "  剪枝 " << cmp.reduced << '\n';
    if (cmp.seen.size() != 5478 || cmp.count != 4520 || cmp.errors ||
        cmp.reduced >= cmp.complete) ok = false;
    for (char who : {'X', 'O'}) {
        Paths p;
        p.walk(Board{}, who);
        cout << "电脑执 " << who << "  胜 " << p.wins << "  和 " << p.draws
             << "  负 " << p.losses << "  路径 " << p.wins + p.draws + p.losses << '\n';
        if (p.losses || !p.draws || !p.wins) ok = false;
    }
    cout << (ok ? "全部检查通过。\n" : "检查未通过。\n");
    return ok;
}
} // namespace checks
