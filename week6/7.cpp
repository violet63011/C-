#include <iostream>

using namespace std;

class Point {
public:
    Point(int xValue = 0, int yValue = 0);

    // 前缀形式：先自增/自减，再返回对象本身的引用
    Point& operator++();
    Point& operator--();

    // 后缀形式：参数中的int只是占位，用来区分前缀和后缀；
    // 先保存原值，自增/自减后返回原值的副本
    Point operator++(int);
    Point operator--(int);

    int getX() const;
    int getY() const;

private:
    int x;
    int y;
};

Point::Point(int xValue, int yValue) : x(xValue), y(yValue) {
}

Point& Point::operator++() {
    ++x;
    ++y;
    return *this;
}

Point& Point::operator--() {
    --x;
    --y;
    return *this;
}

Point Point::operator++(int) {
    Point old(*this);  // 保存自增前的值
    ++(*this);         // 复用前缀版本，x和y各加1
    return old;
}

Point Point::operator--(int) {
    Point old(*this);  // 保存自减前的值
    --(*this);         // 复用前缀版本，x和y各减1
    return old;
}

int Point::getX() const {
    return x;
}

int Point::getY() const {
    return y;
}

// 辅助函数：按 (x, y) 格式输出点
void printPoint(const Point& p) {
    cout << "(" << p.getX() << ", " << p.getY() << ")";
}

int main() {
    int x;
    int y;

    cout << "请输入点Point的坐标x和y：";
    cin >> x >> y;

    Point p(x, y);
    cout << "初始：p = ";
    printPoint(p);
    cout << endl;

    // 前缀 ++p：先自增，表达式的值就是自增后的p
    cout << "++p 后：";
    ++p;
    cout << "p = ";
    printPoint(p);
    cout << endl;

    // 后缀 p++：表达式的值是自增前的旧值，p本身自增
    cout << "p++ 后：";
    Point old = p++;
    cout << "p = ";
    printPoint(p);
    cout << "，p++ 返回的旧值 = ";
    printPoint(old);
    cout << endl;

    // 前缀 --p
    cout << "--p 后：";
    --p;
    cout << "p = ";
    printPoint(p);
    cout << endl;

    // 后缀 p--
    cout << "p-- 后：";
    Point old2 = p--;
    cout << "p = ";
    printPoint(p);
    cout << "，p-- 返回的旧值 = ";
    printPoint(old2);
    cout << endl;

    // 前缀形式返回的是引用，所以可以链式调用：
    cout << "链式调用：++++p 后，p = ";
    ++++p;
    printPoint(p);
    cout << endl;

    return 0;
}
