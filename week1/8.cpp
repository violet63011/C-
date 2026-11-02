#include <iostream>

using namespace std;

int main() {
    long long peaches = 1;  // 第 10 天早上剩下的桃子数

    for (int day = 9; day >= 1; --day) {
        peaches = (peaches + 1) * 2;
    }

    cout << "第一天共摘了 " << peaches << " 个桃子。" << endl;

    return 0;
}
