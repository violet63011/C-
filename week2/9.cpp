#include <iostream>
using namespace std;
bool isPrime(int number) {
    if (number < 2) {
        return false;
    }

    for (int divisor = 2; divisor <= number / divisor; ++divisor) {
        if (number % divisor == 0) {
            return false;
        }
    }
    return true;
}

int main() {
    int number;

    cout << "请输入一个整数：";
    cin >> number;

    if (isPrime(number)) {
        cout << number << " 是质数。" << endl;
    } else {
        cout << number << " 不是质数。" << endl;
    }

    return 0;
}
