#include "13.h"

#include <iostream>

using namespace std;

// 5-13的main()函数单独放在本文件中，与13.cpp一起编译：
// g++ 13.cpp 13main.cpp -o 13
int main() {
    int value;

    cout << "请输入X对象中i的初始值：";
    cin >> value;

    X x(value);
    Y y;
    Z z;

    x.print("创建X对象后");

    y.g(&x);  // 友元函数，i加1
    x.print("Y的成员函数g把i加1后");

    z.f(&x);  // 友元类，i加5
    x.print("Z的成员函数f把i加5后");

    h(&x);  // 友元函数，i加10
    x.print("函数h把i加10后");

    cout << "最终i的值：" << x.getI() << endl;

    return 0;
}
