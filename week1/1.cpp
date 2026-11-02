#include <iostream>

using namespace std;

int main() {
    double profit;  // 单位：元
    cout << "请输入当月利润（单位：元）：";
    cin >> profit;

    if (profit < 0) {
        cout << "利润不能为负数。" << endl;
        return 1;
    }

    double bonus = 0.0;

    if (profit <= 100000.0) {
        bonus = profit * 0.10;
    } else if (profit <= 200000.0) {
        bonus = 100000.0 * 0.10
              + (profit - 100000.0) * 0.075;
    } else if (profit <= 400000.0) {
        bonus = 100000.0 * 0.10
              + 100000.0 * 0.075
              + (profit - 200000.0) * 0.05;
    } else if (profit <= 600000.0) {
        bonus = 100000.0 * 0.10
              + 100000.0 * 0.075
              + 200000.0 * 0.05
              + (profit - 400000.0) * 0.03;
    } else if (profit <= 1000000.0) {
        bonus = 100000.0 * 0.10
              + 100000.0 * 0.075
              + 200000.0 * 0.05
              + 200000.0 * 0.03
              + (profit - 600000.0) * 0.015;
    } else {
        bonus = 100000.0 * 0.10
              + 100000.0 * 0.075
              + 200000.0 * 0.05
              + 200000.0 * 0.03
              + 400000.0 * 0.015
              + (profit - 1000000.0) * 0.01;
    }

    cout << "应发放奖金总数：" << bonus << " 元" << endl;

    return 0;
}
