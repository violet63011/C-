#include "board.h"

using namespace std;

string coord(int k) {
    if (k < 0 || k >= 9) return "-";
    return {char('A' + k % 3), char('1' + k / 3)};
}

int locate(string s) {
    if (s.size() == 1 && s[0] >= '1' && s[0] <= '9') return s[0] - '1';
    if (s.size() != 2) return -1;
    if (s[0] >= 'a' && s[0] <= 'c') s[0] = char(s[0] - 'a' + 'A');
    if (s[0] < 'A' || s[0] > 'C' || s[1] < '1' || s[1] > '3') return -1;
    return (s[1] - '1') * 3 + (s[0] - 'A');
}

// 第九手也可能获胜，先判断连线，最后才判断满盘。
char Board::state() const {
    for (int i = 0; i < 3; ++i) {
        char a = grid[i][0], b = grid[0][i];
        if (a && a == grid[i][1] && a == grid[i][2]) return a;
        if (b && b == grid[1][i] && b == grid[2][i]) return b;
    }
    char c = grid[1][1];
    if (c && ((c == grid[0][0] && c == grid[2][2]) ||
              (c == grid[0][2] && c == grid[2][0]))) return c;
    return used == 9 ? '=' : '.';
}

bool Board::put(int k) {
    if (k < 0 || k >= 9 || get(k) || state() != '.') return false;
    grid[k / 3][k % 3] = turn();
    ++used;
    return true;
}

// 搜索中只撤回当前递归层刚下的棋子。
void Board::undo(int k) {
    grid[k / 3][k % 3] = 0;
    --used;
}

// 九位三进制编码，供枚举测试去重。相同布局的手数和行棋方必然相同。
int Board::key() const {
    int id = 0;
    for (int k = 0; k < 9; ++k)
        id = id * 3 + (get(k) == 'X' ? 1 : get(k) == 'O' ? 2 : 0);
    return id;
}

// 将紧凑棋谱逐手放到空盘，检出重复位置、越界坐标及终局后的多余落子。
bool decode(const string& moves, Board& b) {
    b = Board{};
    if (moves.size() > 18 || moves.size() % 2 != 0) return false;
    for (size_t i = 0; i < moves.size(); i += 2) {
        string token = moves.substr(i, 2);
        int k = locate(token);
        if (coord(k) != token || !b.put(k)) return false;
    }
    return true;
}
