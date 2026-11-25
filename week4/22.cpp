#include <iostream>
#include <string>

using namespace std;

// 递归处理工具函数：把 s[left] 与 s[right] 交换后，
// 再递归处理里面一层，直到 left >= right 为止。
void reverseRange(string& s, int left, int right) {
    if (left >= right) {
        return;
    }

    char temp = s[left];
    s[left] = s[right];
    s[right] = temp;

    reverseRange(s, left + 1, right - 1);
}

// 递归地把字符串 s 倒序。
void reverse(string& s) {
    if (s.size() < 2) {
        return;
    }

    reverseRange(s, 0, static_cast<int>(s.size()) - 1);
}

int main() {
    string s;

    cout << "请输入一个字符串：";
    getline(cin, s);

    if (s.empty()) {
        cout << "字符串为空。" << endl;
        return 1;
    }

    cout << "原字符串：" << s << endl;

    reverse(s);

    cout << "倒序后：  " << s << endl;

    return 0;
}
