#include <iostream>

using namespace std;

// 按 F(n) = F(n-1) + F(n-2) 递归计算。
long long fibonacci(int n) {
    static long long values[93] = {0};

    if (n == 1 || n == 2) {
        return 1;
    }
    if (values[n] != 0) {
        return values[n];
    }

    values[n] = fibonacci(n - 1) + fibonacci(n - 2);
    return values[n];
}

int main() {
    int n;

    cout << "请输入Fibonacci级数的项数n：";
    cin >> n;

    if (n < 1 || n > 92) {
        cout << "n 应在 1~92 之间。" << endl;
        return 1;
    }

    cout << "F" << n << " = " << fibonacci(n) << endl;

    return 0;
}
