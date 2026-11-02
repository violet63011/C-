#include <iostream>

using namespace std;

int main() {
    int n;
    int a;
    cout << "请输入 n 和 a（均为正整数）：";
    cin >> n >> a;

    if (n <= 0 || a <= 0) {
        cout << "n 和 a 必须是正整数。" << endl;
        return 1;
    }

    long long term = 0;
    long long sum = 0;

    cout << "数列：";
    for (int i = 0; i < n; ++i) {
        term = term * 10 + a;
        sum += term;

        if (i > 0) {
            cout << " + ";
        }
        cout << term;
    }

    cout << endl;
    cout << "数列所有项之和：" << sum << endl;

    return 0;
}
