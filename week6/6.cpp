#include <iostream>
#include <string>

using namespace std;

const double PI = 3.14159265358979323846;

// 8-6：抽象基类Shape，派生Rectangle和Circle，
// 二者都实现getArea()和getPerim()。
class Shape {
public:
    explicit Shape(const string& shapeName = "图形");
    virtual ~Shape();

    virtual double getArea() const = 0;   // 纯虚函数：计算面积
    virtual double getPerim() const = 0;  // 纯虚函数：计算周长

    const string& getName() const;
    virtual void print() const;

protected:
    string name;
};

Shape::Shape(const string& shapeName) : name(shapeName) {
}

Shape::~Shape() {
}

const string& Shape::getName() const {
    return name;
}

void Shape::print() const {
    cout << name << "：面积 = " << getArea()
         << "，周长 = " << getPerim() << endl;
}

// 矩形：长和宽
class Rectangle : public Shape {
public:
    Rectangle(double rectWidth, double rectHeight,
              const string& shapeName = "矩形");

    double getArea() const;
    double getPerim() const;

    double getWidth() const;
    double getHeight() const;

protected:
    double width;
    double height;
};

Rectangle::Rectangle(double rectWidth, double rectHeight,
                     const string& shapeName)
    : Shape(shapeName), width(rectWidth), height(rectHeight) {
}

double Rectangle::getArea() const {
    return width * height;
}

double Rectangle::getPerim() const {
    return 2.0 * (width + height);
}

double Rectangle::getWidth() const {
    return width;
}

double Rectangle::getHeight() const {
    return height;
}

// 圆：半径
class Circle : public Shape {
public:
    explicit Circle(double circleRadius, const string& shapeName = "圆");

    double getArea() const;
    double getPerim() const;

    double getRadius() const;

private:
    double radius;
};

Circle::Circle(double circleRadius, const string& shapeName)
    : Shape(shapeName), radius(circleRadius) {
}

double Circle::getArea() const {
    return PI * radius * radius;
}

double Circle::getPerim() const {
    return 2.0 * PI * radius;
}

double Circle::getRadius() const {
    return radius;
}

int main() {
    double rectWidth;
    double rectHeight;
    double circleRadius;

    cout << "请输入矩形的长和宽：";
    cin >> rectWidth >> rectHeight;
    cout << "请输入圆的半径：";
    cin >> circleRadius;

    if (rectWidth <= 0 || rectHeight <= 0 || circleRadius <= 0) {
        cout << "长、宽、半径都必须是正数。" << endl;
        return 1;
    }

    Rectangle rect(rectWidth, rectHeight);
    Circle circle(circleRadius);

    cout << endl;
    rect.print();
    circle.print();

    // 通过基类指针调用：getArea()和getPerim()都是虚函数，
    // 运行时会动态绑定到对应派生类的实现。
    cout << endl << "通过Shape指针调用：" << endl;
    Shape* shapes[] = { &rect, &circle };
    for (int i = 0; i < 2; ++i) {
        cout << "  " << shapes[i]->getName()
             << "的面积 = " << shapes[i]->getArea()
             << "，周长 = " << shapes[i]->getPerim() << endl;
    }

    return 0;
}
