#include "console.h"
#include "ai.h"
#include "archive.h"
#include "board.h"
#include "checks.h"
#include "text.h"
#include <algorithm>
#include <iostream>
#include <random>
#include <string>

using namespace std;

namespace {
constexpr const char* labels[] = {"未标注", "待复盘", "已复盘", "收藏"};
constexpr const char* modes[] = {"", "随机", "搜索"};

struct InputClosed {};
string ask(const string& prompt) {
    cout << prompt << flush;
    string s;
    if (!getline(cin, s)) throw InputClosed{};
    size_t begin = s.find_first_not_of(" \t\r");
    if (begin == string::npos) return "";
    return s.substr(begin, s.find_last_not_of(" \t\r") - begin + 1);
}

int choose(const string& prompt, int high) {
    while (true) {
        int x = text::number(ask(prompt));
        if (x >= 0 && x <= high) return x;
        cout << "请输入 0 到 " << high << " 之间的整数。\n";
    }
}

void openArchive(Archive& archive) {
    LoadReport report = archive.load();
    if (report.missing) {
        cout << "暂无棋谱。完成第一局后自动创建 matches.csv。\n";
        return;
    }
    for (int line : report.badLines)
        cout << "跳过第 " << line << " 行，格式、棋谱或编号有误。\n";
    cout << "已读取 " << archive.list().size() << " 局。\n";
    if (archive.isReadOnly())
        cout << "存档异常，本次只读。请备份并检查 matches.csv 后重启。\n";
}

void show(const Board& b) {
    cout << "\n      A   B   C\n";
    for (int r = 0; r < 3; ++r) {
        cout << "  " << r + 1 << "   ";
        for (int c = 0; c < 3; ++c) {
            int k = 3 * r + c;
            cout << (b.get(k) ? b.get(k) : char('1' + k)) << (c == 2 ? "\n" : " | ");
        }
        if (r < 2) cout << "    ----+---+----\n";
    }
    cout << '\n';
}

void play(Archive& archive, mt19937& gen) {
    int first = choose("先手  1 玩家  2 电脑  0 返回 > ", 2);
    if (first == 0) return;
    Match m;
    m.player = first == 1 ? 'X' : 'O';
    m.level = choose("策略  1 随机落子  2 极大极小搜索  0 返回 > ", 2);
    if (!m.level) return;
    cout << "玩家执 " << m.player << "，X 先行。可输入坐标或格内的数字。\n";
    Board b;
    show(b);
    while (b.state() == '.') {
        int k;
        if (b.turn() == m.player) {
            string s = ask("请落子（如 B2 或 5），q 放弃 > ");
            if (s == "q" || s == "Q") {
                if (choose("放弃后不保存。1 确认放弃  0 继续 > ", 1)) return;
                continue;
            }
            k = locate(s);
            if (k < 0) {
                cout << "坐标无效，请输入 A1 到 C3 或数字 1 到 9。\n";
                continue;
            }
            if (b.get(k)) {
                cout << "该格已有棋子，请选择其他空格。\n";
                continue;
            }
        } else {
            if (m.level == 1) {
                k = randomCell(b, gen);
                cout << "电脑 " << b.turn() << " 落在 " << coord(k) << "。\n";
            } else {
                Advice best = minimax(b);
                k = best.move;
                cout << "电脑 " << b.turn() << " 落在 " << coord(k) << "。"
                     << "X 视角评分 " << best.value << "，访问 " << best.nodes << " 个节点。\n";
            }
        }
        if (!b.put(k)) {
            cout << "落子失败，本局终止。\n";
            return;
        }
        m.moves += coord(k);
        show(b);
    }
    m.end = b.state();
    cout << m.result() << "，共 " << b.size() << " 手。棋谱 " << m.moves << '\n';
    if (archive.isReadOnly() || archive.full()) {
        cout << "存档只读或编号已用尽，本局未保存。\n";
        return;
    }
    int id = archive.add(m);
    if (id) cout << "已保存棋谱 #" << id << "。\n";
    else cout << "保存失败，请检查工作目录的写入权限。\n";
}

// 从同一个局面比较最优着法和实战着法。评分由终局空格数决定，跨步可比。
void explain(Board b, int actual) {
    Advice best = minimax(b);
    cout << "轮到 " << b.turn() << "，建议 " << coord(best.move)
         << "，评分 " << best.value << "，访问 " << best.nodes << " 个节点。\n";
    b.put(actual);
    int value = minimax(b).value;
    cout << "实走 " << coord(actual) << "，评分 " << value
         << (value == best.value ? "，与推荐同分。\n" : "，本手可以改进。\n")
         << "分数以 X 为准，正数为 X 必胜，负数为 O 必胜，0 为双方最优时和棋。\n";
}

void replay(Archive& archive, const Match& m) {
    int step = 0, total = int(m.moves.size() / 2);
    while (true) {
        Board b;
        decode(m.moves.substr(0, 2 * step), b);
        cout << "\n棋谱 #" << m.id << "  " << labels[m.tag] << "  第 "
             << step << "/" << total << " 手";
        if (step) cout << "  " << (step % 2 ? 'X' : 'O') << " 下在 "
                       << m.moves.substr(2 * step - 2, 2);
        cout << '\n';
        show(b);
        if (step == total) cout << "终局  " << m.result() << '\n';
        string op = ask("回车 下一手 | p 上一手 | 数字 跳转 | h 分析下一手 | t 标记 | q 返回 > ");
        if (op == "q" || op == "Q") return;
        if (op.empty()) step = min(step + 1, total);
        else if (op == "p" || op == "P") step = max(0, step - 1);
        else if (op == "h" || op == "H") {
            if (step == total) cout << "已经到终局，请退回前面任一手分析。\n";
            else explain(b, locate(m.moves.substr(2 * step, 2)));
        } else if (op == "t" || op == "T") {
            int tag = choose("0 未标注  1 待复盘  2 已复盘  3 收藏 > ", 3);
            if (archive.isReadOnly()) cout << "存档只读，不能修改标记。\n";
            else if (archive.changeTag(m.id, tag)) cout << "标记已保存。\n";
            else cout << "写入失败，已恢复原标记。\n";
        } else {
            int n = text::number(op);
            if (n >= 0 && n <= total) step = n;
            else cout << "请使用菜单命令，或输入 0 到 " << total << " 的手数。\n";
        }
    }
}

void browse(Archive& archive) {
    const auto& rows = archive.list();
    if (rows.empty()) {
        cout << "还没有完成的对局。\n";
        return;
    }
    for (auto it = rows.rbegin(); it != rows.rend(); ++it) {
        cout << "#" << it->id << "  玩家 " << it->player << "  " << modes[it->level]
             << "  " << it->result() << "  " << labels[it->tag] << "  " << it->moves << '\n';
    }
    while (true) {
        int id = choose("输入棋谱编号复盘或修改标记，0 返回 > ", 999999999);
        if (id == 0) return;
        for (const auto& m : rows) {
            if (m.id == id) {
                replay(archive, m);
                return;
            }
        }
        cout << "找不到这个编号。\n";
    }
}

void statistics(const Archive& archive) {
    const auto& rows = archive.list();
    cout << "共 " << rows.size() << " 局，以下均从玩家角度统计。\n";
    for (int level : {1, 2}) {
        for (char player : {'X', 'O'}) {
            int w = 0, d = 0, l = 0;
            for (const auto& m : rows) {
                if (m.level != level || m.player != player) continue;
                if (m.end == '=') ++d;
                else if (m.end == player) ++w;
                else ++l;
            }
            cout << modes[level] << "对手  玩家" << (player == 'X' ? "先手" : "后手")
                 << "  胜 " << w << "  和 " << d << "  负 " << l << '\n';
        }
    }
}
} // namespace

void runConsole() {
    cout << "井字棋人机对战系统\n";
    Archive archive;
    openArchive(archive);
    mt19937 gen(random_device{}());
    try {
        while (true) {
            cout << "\n1 开始对局    2 棋谱管理与复盘    3 战绩统计    4 自动测试    0 退出\n";
            switch (choose("请选择 > ", 4)) {
                case 1: play(archive, gen); break;
                case 2: browse(archive); break;
                case 3: statistics(archive); break;
                case 4: checks::run(); break;
                case 0: return;
            }
        }
    } catch (const InputClosed&) {
        cout << "\n输入结束，已退出。\n";
    }
}
