#include <iostream>

using namespace std;

long long gcd(int first, int second) {
    long long a = first;
    long long b = second;

    if (a < 0) {
        a = -a;
    }
    if (b < 0) {
        b = -b;
    }

    while (b != 0) {
        long long remainder = a % b;
        a = b;
        b = remainder;
    }

    return a;
}

long long lcm(int first, int second) {
    if (first == 0 || second == 0) {
        return 0;
    }

    long long divisor = gcd(first, second);
    long long result = (static_cast<long long>(first) / divisor) * second;

    return result < 0 ? -result : result;
}

int main() {
    int first;
    int second;

    cout << "请输入两个整数：";
    cin >> first >> second;

    if (first == 0 && second == 0) {
        cout << "0 和 0 没有最小公倍数。" << endl;
        return 1;
    }

    cout << "最大公约数：" << gcd(first, second) << endl;
    cout << "最小公倍数：" << lcm(first, second) << endl;

    return 0;
}
