#include <iostream>

using namespace std;

const double PI = 3.14159265358979323846;

// SimpleCircle：用指针成员 itsRadius 保存半径值。
// 既然成员是指针，就必须自己管理这块堆内存：
//   构造时 new，析构时 delete，复制时做深拷贝。
class SimpleCircle {
public:
    explicit SimpleCircle(int radius = 0);
    SimpleCircle(const SimpleCircle& other);             // 复制构造：深拷贝
    SimpleCircle& operator=(const SimpleCircle& other);  // 赋值：深拷贝
    ~SimpleCircle();

    int getRadius() const;
    void setRadius(int radius);

    double getArea() const;
    double getCircumference() const;
    void print() const;

private:
    int* itsRadius;
};

SimpleCircle::SimpleCircle(int radius) {
    if (radius < 0) {
        radius = 0;
    }

    itsRadius = new int(radius);
}

SimpleCircle::SimpleCircle(const SimpleCircle& other) {
    // 深拷贝：为新对象单独申请一块内存，而不是共用 other 的指针
    itsRadius = new int(*other.itsRadius);
}

SimpleCircle& SimpleCircle::operator=(const SimpleCircle& other) {
    if (this != &other) {
        *itsRadius = *other.itsRadius;  // 两个对象都已有内存，按值覆盖即可
    }

    return *this;
}

SimpleCircle::~SimpleCircle() {
    delete itsRadius;
    itsRadius = 0;
}

int SimpleCircle::getRadius() const {
    return *itsRadius;
}

void SimpleCircle::setRadius(int radius) {
    if (radius >= 0) {
        *itsRadius = radius;
    }
}

double SimpleCircle::getArea() const {
    return PI * (*itsRadius) * (*itsRadius);
}

double SimpleCircle::getCircumference() const {
    return 2.0 * PI * (*itsRadius);
}

void SimpleCircle::print() const {
    cout << "半径 = " << *itsRadius
         << "，面积 = " << getArea()
         << "，周长 = " << getCircumference() << endl;
}

int main() {
    int radius;

    cout << "请输入圆的半径：";
    cin >> radius;

    if (radius < 0) {
        cout << "半径不能为负数。" << endl;
        return 1;
    }

    SimpleCircle circle(radius);
    cout << "创建圆对象后：";
    circle.print();

    circle.setRadius(radius + 10);
    cout << "把半径改为" << radius + 10 << "后：";
    circle.print();

    // 复制构造：copy 拥有自己独立的内存，修改它不影响 circle
    SimpleCircle copy(circle);
    copy.setRadius(1);
    cout << "复制对象copy修改半径后：" << endl;
    cout << "  circle：";
    circle.print();
    cout << "  copy：  ";
    copy.print();

    // 赋值运算符：同样互不影响
    SimpleCircle another;
    another = circle;
    another.setRadius(2);
    cout << "赋值对象another修改半径后：" << endl;
    cout << "  circle：";
    circle.print();
    cout << "  another：";
    another.print();

    return 0;
}
