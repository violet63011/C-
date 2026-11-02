#include <iostream>

using namespace std;

bool isArmstrongNumber(int number) {
    int original = number;
    int sum = 0;

    while (number > 0) {
        int digit = number % 10;
        sum += digit * digit * digit;
        number /= 10;
    }

    return sum == original;
}

int main() {
    int number;
    cout << "请输入一个三位整数：";
    cin >> number;

    if (number < 100 || number > 999) {
        cout << "请输入三位整数。" << endl;
        return 1;
    }

    if (isArmstrongNumber(number)) {
        cout << number << " 是三位水仙花数。" << endl;
    } else {
        cout << number << " 不是三位水仙花数。" << endl;
    }

    cout << "所有三位水仙花数：";
    bool first = true;

    for (int i = 100; i <= 999; ++i) {
        if (isArmstrongNumber(i)) {
            if (!first) {
                cout << " ";
            }
            cout << i;
            first = false;
        }
    }
    cout << endl;

    return 0;
}
