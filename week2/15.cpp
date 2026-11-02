#include <iostream>

using namespace std;

// 整型版本：指数为负数时返回0。
int getPower(int x, int y) {
    if (y < 0) {
        return 0;
    }
    if (y == 0) {
        return 1;
    }

    return x * getPower(x, y - 1);
}

// 实型版本：支持负指数，结果用double保存。
double getPower(double x, int y) {
    if (y == 0) {
        return 1.0;
    }
    if (y > 0) {
        return x * getPower(x, y - 1);
    }

    return 1.0 / getPower(x, -y);
}

int main() {
    int a;
    double b;
    int m;

    cout << "请输入整数a作为底数：";
    cin >> a;
    cout << "请输入实数b作为底数：";
    cin >> b;
    cout << "请输入整数m作为指数：";
    cin >> m;

    if (m < 0 && (a == 0 || b == 0.0)) {
        cout << "指数为负数时，底数不能为0。" << endl;
        return 1;
    }

    cout << "a^m（整型版本）= " << getPower(a, m) << endl;
    cout << "a^m（实型版本）= "
         << getPower(static_cast<double>(a), m) << endl;

    cout << "b^m（实型版本）= " << getPower(b, m) << endl;

    return 0;
}
