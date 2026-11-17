#ifndef WEEK3_13_H
#define WEEK3_13_H

// 5-13：类X、Y、Z和全局函数h()之间的友元关系。
// 类的定义放在本头文件中，成员函数的实现在13.cpp中，main()在13main.cpp中。
// 编译：g++ 13.cpp 13main.cpp -o 13

class X;  // 前向声明，Y::g的参数要用到X

class Y {
public:
    void g(X* x);  // Y的成员函数g是X的友元函数，把X的成员i加1
};

class X {
public:
    explicit X(int value = 0);

    int getI() const;
    void print(const char* label) const;

    friend void Y::g(X* x);  // 声明Y的成员函数g为友元函数
    friend class Z;          // 声明Z为友元类
    friend void h(X* x);     // 声明全局函数h为友元函数

private:
    int i;
};

class Z {
public:
    void f(X* x);  // 友元类Z的成员函数，把X的成员i加5
};

void h(X* x);  // 全局函数，把X的成员i加10

#endif
