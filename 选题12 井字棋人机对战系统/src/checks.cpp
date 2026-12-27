#include "game.h"
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>

using namespace std;

namespace {
// 文件用例和内置用例同格式，每行依次为名称、棋谱、状态、推荐坐标、评分。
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

bool checkCases(istream& input) {
    string line;
    set<string> names;
    int total = 0, passed = 0, lineNo = 0;
    while (getline(input, line)) {
        cleanLine(line, ++lineNo);
        istringstream row(line);
        string name, moves, state, best, score, extra;
        if (!(row >> name) || name[0] == '#') continue;
        ++total;
        if (!(row >> moves >> state >> best >> score) || (row >> extra) ||
            !names.insert(name).second) {
            cout << "第 " << lineNo << " 行列数有误或名称重复。\n";
            continue;
        }
        Board board;
        bool legal = board.replay(moves == "-" ? "" : moves);
        string status(1, board.state());
        if (status == ".") status = "PLAY";
        if (status == "=") status = "DRAW";
        if (!legal) status = "BAD";
        Advice answer = legal ? minimax(board) : Advice{};
        string value = legal ? to_string(answer.score) : "-";
        bool ok = status == state && coord(answer.move) == best && value == score;
        if (ok) ++passed;
        cout << (ok ? "[通过] " : "[失败] ") << name << "  " << status
             << "  " << coord(answer.move) << "  " << value;
        if (!ok) cout << "  预期 " << state << " " << best << " " << score;
        cout << '\n';
    }
    cout << "固定用例 " << passed << "/" << total << '\n';
    return total > 0 && passed == total && !input.bad();
}

// 比较搜索策略时，按九格的内容去重。同一布局只比较一次。
string layout(const Board& board) {
    string key;
    for (int i = 0; i < 9; ++i) key += board.at(i);
    return key;
}

struct Comparison {
    set<string> seen;
    int count = 0, errors = 0;
    long long complete = 0, reduced = 0;
    mt19937 rng{12};

    void visit(const Board& board) {
        string key = layout(board);
        if (!seen.insert(key).second || board.state() != '.') return;
        ++count;
        Board first = board, second = board;
        Advice full = minimax(first, false), cut = minimax(second);
        complete += full.nodes;
        reduced += cut.nodes;
        if (board.size() == 0) {
            cout << "空盘  完整 " << full.nodes << "  剪枝 " << cut.nodes
                 << "  首选 " << coord(cut.move) << "  评分 " << cut.score << '\n';
            if (full.nodes != 549946 || cut.nodes >= full.nodes) ++errors;
        }
        bool restored = layout(first) == key && layout(second) == key &&
                        first.size() == board.size() && second.size() == board.size();
        bool consistent = full.move == cut.move && full.score == cut.score && cut.nodes <= full.nodes;
        if (!restored || !consistent || !first.put(cut.move) || !second.put(randomCell(board, rng)))
            ++errors;
        for (int cell = 0; cell < 9; ++cell) {
            Board next = board;
            if (next.put(cell)) visit(next);
        }
    }
};

// 检验不败时保留每条对局路径。电脑只走推荐手，玩家尝试所有合法应对。
struct Paths {
    int wins = 0, draws = 0, losses = 0;

    void visit(Board board, char computer) {
        char end = board.state();
        if (end != '.') {
            if (end == '=') ++draws;
            else if (end == computer) ++wins;
            else ++losses;
            return;
        }
        if (board.turn() == computer) {
            if (board.put(minimax(board).move)) visit(board, computer);
            else ++losses;
            return;
        }
        for (int cell = 0; cell < 9; ++cell) {
            Board next = board;
            if (next.put(cell)) visit(next, computer);
        }
    }
};
} // namespace

bool runChecks() {
    ifstream file("positions.txt", ios::binary);
    istringstream builtIn(builtInCases);
    cout << (file ? "读取 positions.txt。\n" : "使用内置测试用例。\n");
    bool ok = file ? checkCases(file) : checkCases(builtIn);
    Comparison cmp;
    cmp.visit(Board{});
    cout << "可达布局 " << cmp.seen.size() << "  非终局 " << cmp.count
         << "  异常 " << cmp.errors << '\n'
         << "从各非终局分别搜索  完整 " << cmp.complete << "  剪枝 " << cmp.reduced << '\n';
    if (cmp.seen.size() != 5478 || cmp.count != 4520 || cmp.errors || cmp.reduced >= cmp.complete)
        ok = false;
    for (char computer : {'X', 'O'}) {
        Paths paths;
        paths.visit(Board{}, computer);
        cout << "电脑执 " << computer << "  胜 " << paths.wins << "  和 " << paths.draws
             << "  负 " << paths.losses << "  路径 " << paths.wins + paths.draws + paths.losses << '\n';
        if (paths.losses || !paths.wins || !paths.draws) ok = false;
    }
    cout << (ok ? "全部检查通过。\n" : "检查未通过。\n");
    return ok;
}
