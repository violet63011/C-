#include <iostream>

using namespace std;

int main() {
    long long number;
    cout << "请输入一个整数：";
    cin >> number;

    if (number < 0) {
        cout << "负数不是回文数。" << endl;
        return 0;
    }

    long long original = number;
    long long reversed = 0;

    while (number > 0) {
        reversed = reversed * 10 + number % 10;
        number /= 10;
    }

    if (original == reversed) {
        cout << original << " 是回文数。" << endl;
    } else {
        cout << original << " 不是回文数。" << endl;
    }

    return 0;
}
