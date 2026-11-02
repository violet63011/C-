#include <iostream>
using namespace std;
short int divide(unsigned short int first, unsigned short int second) {
    if (second == 0) {
        return -1;
    }

    return static_cast<short int>(first / second);
}

int main() {
    unsigned short int first;
    unsigned short int second;

    cout << "请输入两个无符号短整数（被除数 除数）：";
    cin >> first >> second;

    short int result = divide(first, second);

    if (second == 0) {
        cout << "除数为0，函数返回：" << result << "（表示错误）" << endl;
    } else {
        cout << "结果：" << result << endl;
    }

    return 0;
}
