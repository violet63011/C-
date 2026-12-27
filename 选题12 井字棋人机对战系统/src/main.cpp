#include "game.h"
#include <algorithm>
#include <iostream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

const char* const tags[] = {"未标注", "待复盘", "已复盘", "收藏"};
const char* const modes[] = {"", "随机", "搜索"};

struct InputClosed {};

string ask(const string& prompt) {
    cout << prompt << flush;
    string s;
    if (!getline(cin, s)) throw InputClosed{};
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    s = s.substr(first, s.find_last_not_of(" \t\r") - first + 1);
    if (s.size() == 1 && s[0] >= 'A' && s[0] <= 'Z') s[0] = char(s[0] - 'A' + 'a');
    return s;
}

int choose(const string& prompt, int high) {
    while (true) {
        int n = number(ask(prompt));
        if (n >= 0 && n <= high) return n;
        cout << "请输入 0 到 " << high << " 之间的整数。\n";
    }
}

void show(const Board& board) {
    cout << "\n      A   B   C\n";
    for (int row = 0; row < 3; ++row) {
        cout << "  " << row + 1 << "   ";
        for (int col = 0; col < 3; ++col) {
            int cell = row * 3 + col;
            char piece = board.at(cell);
            cout << (piece ? piece : char('1' + cell)) << (col == 2 ? "\n" : " | ");
        }
        if (row < 2) cout << "    ----+---+----\n";
    }
    cout << '\n';
}

int computerMove(Board& board, int level) {
    static mt19937 rng(random_device{}());
    Advice best;
    if (level == 1) best.move = randomCell(board, rng);
    else best = minimax(board);
    cout << "电脑 " << board.turn() << " 落在 " << coord(best.move) << "。";
    if (level == 2) cout << "X 视角评分 " << best.score << "，访问 " << best.nodes << " 个节点。";
    cout << '\n';
    return best.move;
}

void play(Archive& archive) {
    int first = choose("先手  1 玩家  2 电脑  0 返回 > ", 2);
    if (!first) return;
    Match match;
    match.player = first == 1 ? 'X' : 'O';
    match.level = choose("策略  1 随机落子  2 极大极小搜索  0 返回 > ", 2);
    if (!match.level) return;

    cout << "玩家执 " << match.player << "，X 先行。可输入坐标或格内的数字。\n";
    Board board;
    show(board);
    while (board.state() == '.') {
        int cell;
        if (board.turn() == match.player) {
            string input = ask("请落子（如 B2 或 5），q 放弃 > ");
            if (input == "q") {
                if (choose("放弃后不保存。1 确认放弃  0 继续 > ", 1)) return;
                continue;
            }
            cell = locate(input);
        } else {
            cell = computerMove(board, match.level);
        }
        if (!board.put(cell)) {
            cout << (cell < 0 ? "坐标无效，请输入 A1 到 C3 或数字 1 到 9。\n"
                              : "该格已有棋子，请选择其他空格。\n");
            continue;
        }
        match.moves += coord(cell);
        show(board);
    }
    match.end = board.state();
    cout << match.result() << "，共 " << board.size() << " 手。棋谱 " << match.moves << '\n';
    int id = archive.nextId();
    if (archive.isReadOnly() || id > maxId) cout << "存档只读或编号已用尽，本局未保存。\n";
    else if (archive.store(id, match)) cout << "已保存棋谱 #" << id << "。\n";
    else cout << "保存失败，请检查工作目录的写入权限。\n";
}

// 用棋盘副本试走实战落点，回放进度不受影响。
void explain(Board board, int actual) {
    Advice best = minimax(board);
    cout << "轮到 " << board.turn() << "，建议 " << coord(best.move)
         << "，评分 " << best.score << "，访问 " << best.nodes << " 个节点。\n";
    board.put(actual);
    int score = minimax(board).score;
    cout << "实走 " << coord(actual) << "，评分 " << score
         << (score == best.score ? "，与推荐同分。\n" : "，本手可以改进。\n")
         << "双方都走最优时，正分 X 胜，负分 O 胜，0 分和棋。\n";
}

void replay(Archive& archive, int id) {
    int step = 0;
    while (true) {
        Match match = archive.list().at(id);
        int total = int(match.moves.size() / 2);
        Board board;
        board.replay(match.moves.substr(0, 2 * step));
        cout << "\n棋谱 #" << id << "  " << tags[match.tag] << "  第 " << step << "/" << total << " 手";
        if (step) cout << "  " << (step % 2 ? 'X' : 'O') << " 下在 "
                       << match.moves.substr(2 * step - 2, 2);
        show(board);
        if (step == total) cout << "终局  " << match.result() << '\n';
        string op = ask("回车 下一手 | p 上一手 | 数字 跳转 | h 分析下一手 | t 标记 | q 返回 > ");
        if (op == "q") return;
        if (op.empty()) step = min(step + 1, total);
        else if (op == "p") step = max(0, step - 1);
        else if (op == "h") {
            if (step == total) cout << "已经到终局，请退回前面任一手分析。\n";
            else explain(board, locate(match.moves.substr(2 * step, 2)));
        } else if (op == "t") {
            match.tag = choose("0 未标注  1 待复盘  2 已复盘  3 收藏 > ", 3);
            if (archive.isReadOnly()) cout << "存档只读，不能修改标记。\n";
            else if (archive.store(id, match)) cout << "标记已保存。\n";
            else cout << "写入失败，已恢复原标记。\n";
        } else {
            int target = number(op);
            if (target >= 0 && target <= total) step = target;
            else cout << "请输入菜单命令或 0 到 " << total << " 的手数。\n";
        }
    }
}

void browse(Archive& archive) {
    const Matches& rows = archive.list();
    if (rows.empty()) {
        cout << "还没有完成的对局。\n";
        return;
    }
    for (auto it = rows.rbegin(); it != rows.rend(); ++it) {
        const auto& [id, m] = *it;
        cout << "#" << id << "  玩家 " << m.player << "  " << modes[m.level]
             << "  " << m.result() << "  " << tags[m.tag] << "  " << m.moves << '\n';
    }
    int id = choose("输入棋谱编号复盘或修改标记，0 返回 > ", maxId);
    while (id && !rows.count(id)) id = choose("找不到这个编号，请重试，0 返回 > ", maxId);
    if (id) replay(archive, id);
}

void statistics(const Matches& rows) {
    cout << "共 " << rows.size() << " 局，以下均从玩家角度统计。\n";
    for (int level : {1, 2}) {
        for (char player : {'X', 'O'}) {
            int wins = 0, draws = 0, losses = 0;
            for (const auto& [id, m] : rows) {
                if (m.level != level || m.player != player) continue;
                if (m.end == '=') ++draws;
                else if (m.end == player) ++wins;
                else ++losses;
            }
            cout << modes[level] << "对手  玩家" << (player == 'X' ? "先手" : "后手")
                 << "  胜 " << wins << "  和 " << draws << "  负 " << losses << '\n';
        }
    }
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc == 2 && string(argv[1]) == "--check") return runChecks() ? 0 : 1;
    cout << "井字棋人机对战系统\n";
    Archive archive;
    cout << archive.load();
    try {
        while (true) {
            cout << "\n1 开始对局    2 棋谱管理与复盘    3 战绩统计    4 自动测试    0 退出\n";
            switch (choose("请选择 > ", 4)) {
                case 1: play(archive); break;
                case 2: browse(archive); break;
                case 3: statistics(archive.list()); break;
                case 4: runChecks(); break;
                case 0: return 0;
            }
        }
    } catch (const InputClosed&) {
        cout << "\n输入结束，已退出。\n";
    }
}
