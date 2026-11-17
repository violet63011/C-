#include "13.h"

#include <iostream>

using namespace std;

X::X(int value) : i(value) {
}

int X::getI() const {
    return i;
}

void X::print(const char* label) const {
    cout << label << "：i = " << i << endl;
}

// 友元函数g可以访问X的私有成员i。
void Y::g(X* x) {
    x->i += 1;
}

// 友元类Z的成员函数f也可以访问X的私有成员i。
void Z::f(X* x) {
    x->i += 5;
}

// 友元函数h同样可以访问X的私有成员i。
void h(X* x) {
    x->i += 10;
}
