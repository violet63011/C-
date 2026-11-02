#include <iostream>

using namespace std;

int main() {
    cout << "九九乘法表：" << endl;

    for (int i = 1; i <= 9; ++i) {
        for (int j = 1; j <= i; ++j) {
            cout << j << "×" << i << "=" << i * j;
            if (j < i) {
                cout << "\t";
            }
        }
        cout << endl;
    }

    return 0;
}
