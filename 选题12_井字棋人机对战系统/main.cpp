// 高级语言程序设计综合实验  选题 12  井字棋人机对战系统
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
#include "game.h"
#include "history.h"
#include "tests.h"

using namespace std;

struct EndOfInput {};

// 整行读取，拒绝空行、溢出和 "2abc" 这类带尾缀的输入。
int readNumber(const string& prompt, int low, int high) {
    while (true) {
        cout << prompt;
        string line, extra;
        if (!getline(cin, line)) throw EndOfInput{};
        istringstream stream(line);
        int n;
        if ((stream >> n) && !(stream >> extra) && low <= n && n <= high) return n;
        cout << "输入无效，请输入 " << low << " 到 " << high << " 的整数。\n";
    }
}

void display(const Board& b) {
    cout << '\n';
    for (int i = 1; i <= 9; ++i) {
        char c = b.at(i) ? b.at(i) : static_cast<char>('0' + i);
        cout << ' ' << c << ' ';
        if (i % 3) cout << '|';
        else if (i < 9) cout << "\n---+---+---\n";
        else cout << "\n\n";
    }
}

string outcome(const Record& r) {
    if (r.result == 'D') return "和棋";
    return r.result == r.human ? "玩家胜" : "电脑胜";
}

void playGame(History& history, mt19937& rng) {
    Record r;
    int order = readNumber("请选择  1. 玩家先手(X)  2. 电脑先手(X)  0. 返回 > ", 0, 2);
    if (!order) return;
    r.human = order == 1 ? 'X' : 'O';
    int mode = readNumber("电脑策略  1. 随机  2. 极大极小搜索  0. 返回 > ", 0, 2);
    if (!mode) return;
    r.mode = mode == 1 ? 'R' : 'S';
    cout << "玩家执 " << r.human << "，电脑执 " << other(r.human) << "。X 先行。\n";
    Board b;
    display(b);
    while (b.result() == '-') {
        int pos;
        if (b.turn() == r.human) {
            pos = readNumber("输入空格编号 1~9，输入 0 放弃本局 > ", 0, 9);
            if (!pos) {
                if (readNumber("未完成的棋局不会保存。1. 放弃  0. 继续 > ", 0, 1))
                    return;
                continue;
            }
            if (!b.play(pos)) {
                cout << "该格已有棋子，请重新选择。\n";
                continue;
            }
        } else {
            if (r.mode == 'R') {
                pos = randomMove(b, rng);
                cout << "电脑随机落子 " << pos << '\n';
            } else {
                Decision d = Search().choose(b);
                pos = d.pos;
                cout << "电脑落子 " << pos << "，评分 " << d.score
                     << "，访问节点 " << d.nodes << '\n';
            }
            if (!b.play(pos)) {
                cout << "电脑落子异常，本局已中止。\n";
                return;
            }
        }
        r.moves += static_cast<char>('0' + pos);
        display(b);
    }
    r.result = b.result();
    cout << "本局结果  " << outcome(r) << "，共 " << r.moves.size()
         << " 手。棋谱 " << r.moves << '\n';
    int id = history.add(r);
    if (id) cout << "已保存为第 " << id << " 局。\n";
    else cout << "保存失败，请检查存档及目录写入权限。\n";
}

void replay(const Record& r) {
    int step = 0;
    int total = static_cast<int>(r.moves.size());
    while (true) {
        Board b;
        for (int i = 0; i < step; ++i) b.play(r.moves[i] - '0');
        cout << "第 " << step << "/" << total << " 手";
        if (step) cout << "  " << other(b.turn()) << " 落在 " << r.moves[step - 1];
        cout << '\n';
        display(b);
        if (step == total) cout << "终局  " << outcome(r) << '\n';
        int op = readNumber("1. 下一手  2. 上一手  3. 看终局  4. 回开局  0. 返回 > ", 0, 4);
        if (!op) return;
        if (op == 1 && step < total) ++step;
        if (op == 2 && step > 0) --step;
        if (op == 3) step = total;
        if (op == 4) step = 0;
    }
}

void browse(History& history, bool edit) {
    const auto& records = history.records();
    if (records.empty()) {
        cout << "暂无对局，请先完成一局。\n";
        return;
    }
    cout << "按编号倒序显示，* 表示收藏。\n";
    for (auto it = records.rbegin(); it != records.rend(); ++it) {
        const Record& r = it->second;
        cout << (r.star ? "* " : "  ") << it->first << "  玩家执 " << r.human
             << (r.mode == 'R' ? "  随机  " : "  搜索  ") << outcome(r)
             << "  棋谱 " << r.moves << '\n';
    }
    int id = readNumber(edit ? "输入编号切换收藏，0 返回 > " : "输入编号回放，0 返回 > ",
                        0, records.rbegin()->first);
    if (!id) return;
    auto it = records.find(id);
    if (it == records.end()) cout << "该编号不存在。\n";
    else if (!edit) replay(it->second);
    else if (!history.toggle(id)) cout << "修改失败，原收藏状态未变。\n";
    else cout << (it->second.star ? "已收藏。\n" : "已取消收藏。\n");
}

void statistics(const History& history) {
    cout << "共 " << history.records().size() << " 局，以下按玩家视角统计。\n";
    for (char mode : {'R', 'S'}) {
        int wins = 0, draws = 0, losses = 0;
        for (const auto& item : history.records()) {
            const Record& r = item.second;
            if (r.mode != mode) continue;
            if (r.result == 'D') ++draws;
            else if (r.result == r.human) ++wins;
            else ++losses;
        }
        cout << (mode == 'R' ? "随机" : "搜索") << "对手  胜 " << wins
             << "  和 " << draws << "  负 " << losses << '\n';
    }
}

int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    if (argc == 2 && string(argv[1]) == "--test") return tests::run() ? 0 : 1;
    History history;
    mt19937 rng(random_device{}());
    cout << "井字棋人机对战系统\n" << history.load() << '\n';
    try {
        while (true) {
            cout << "\n1. 新对局       2. 查询与回放    3. 修改收藏\n"
                    "4. 战绩统计     5. 自动测试      0. 退出\n";
            switch (readNumber("请选择 > ", 0, 5)) {
                case 1: playGame(history, rng); break;
                case 2: browse(history, false); break;
                case 3: browse(history, true); break;
                case 4: statistics(history); break;
                case 5: tests::run(); break;
                case 0: return 0;
            }
        }
    } catch (const EndOfInput&) {
        cout << "\n输入结束，程序退出。\n";
    }
}
