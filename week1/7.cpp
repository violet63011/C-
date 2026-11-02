#include <iostream>

using namespace std;

int main() {
    long long pairs[21] = {0};
    pairs[1] = 1;
    pairs[2] = 1;

    for (int month = 3; month <= 20; ++month) {
        pairs[month] = pairs[month - 1] + pairs[month - 2];
    }

    cout << "月份\t兔子对数\t兔子总数" << endl;
    for (int month = 1; month <= 20; ++month) {
        cout << month << "\t"
             << pairs[month] << "\t\t"
             << pairs[month] * 2 << endl;
    }

    return 0;
}
