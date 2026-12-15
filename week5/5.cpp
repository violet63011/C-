#include <iostream>
#include <string>

using namespace std;

const double PI = 3.14159265358979323846;

// 基类Shape：给出统一的接口getArea()，本身不对应任何具体图形，
// 所以把getArea()写成纯虚函数，Shape成为一个抽象类。
class Shape {
public:
    explicit Shape(const string& shapeName = "图形");
    virtual ~Shape();  // 类中有虚函数，析构函数也应该声明为虚函数

    virtual double getArea() const = 0;  // 纯虚函数，由派生类实现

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
    cout << name << "：面积 = " << getArea() << endl;
}

// 矩形：用长和宽计算面积
class Rectangle : public Shape {
public:
    Rectangle(double rectWidth, double rectHeight,
              const string& shapeName = "矩形");

    double getArea() const;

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

double Rectangle::getWidth() const {
    return width;
}

double Rectangle::getHeight() const {
    return height;
}

// 正方形：从Rectangle派生，长和宽相等，
// 直接复用Rectangle的getArea()，不用再写一遍。
class Square : public Rectangle {
public:
    explicit Square(double side);

    double getSide() const;
};

Square::Square(double side) : Rectangle(side, side, "正方形") {
}

double Square::getSide() const {
    return width;  // width是Rectangle的protected成员，派生类可以直接访问
}

// 圆：用半径计算面积
class Circle : public Shape {
public:
    explicit Circle(double circleRadius, const string& shapeName = "圆");

    double getArea() const;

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

double Circle::getRadius() const {
    return radius;
}

int main() {
    double rectWidth;
    double rectHeight;
    double circleRadius;
    double squareSide;

    cout << "请输入矩形的长和宽：";
    cin >> rectWidth >> rectHeight;
    cout << "请输入圆的半径：";
    cin >> circleRadius;
    cout << "请输入正方形的边长：";
    cin >> squareSide;

    if (rectWidth <= 0 || rectHeight <= 0
        || circleRadius <= 0 || squareSide <= 0) {
        cout << "长、宽、半径、边长都必须是正数。" << endl;
        return 1;
    }

    Rectangle rect(rectWidth, rectHeight);
    Circle circle(circleRadius);
    Square square(squareSide);

    cout << endl;
    rect.print();
    circle.print();
    square.print();

    // 通过基类指针统一调用：getArea()是虚函数，
    // 运行时会动态绑定到各对象自己的实现上。
    cout << endl << "通过Shape指针调用：" << endl;
    Shape* shapes[] = { &rect, &circle, &square };
    for (int i = 0; i < 3; ++i) {
        cout << "  " << shapes[i]->getName()
             << "的面积 = " << shapes[i]->getArea() << endl;
    }

    return 0;
}
