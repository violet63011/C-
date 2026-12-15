#include <iostream>

using namespace std;

// BaseClass和DerivedClass各有一对同名的fn1()、fn2()。
// 这里故意不加virtual，用来观察“静态绑定”的效果：
// 通过基类指针调用时，编译器按指针的静态类型（BaseClass）选择函数，
// 不会去管它实际指向的是不是DerivedClass对象。
class BaseClass {
public:
    BaseClass();

    void fn1() const;
    void fn2() const;

private:
    int baseValue;
};

BaseClass::BaseClass() : baseValue(100) {
}

void BaseClass::fn1() const {
    cout << "BaseClass::fn1()，baseValue = " << baseValue << endl;
}

void BaseClass::fn2() const {
    cout << "BaseClass::fn2()，baseValue = " << baseValue << endl;
}

// 派生类中重新定义了同名的fn1()、fn2()，
// 它们会把基类中的同名函数“隐藏”起来。
class DerivedClass : public BaseClass {
public:
    DerivedClass();

    void fn1() const;
    void fn2() const;

private:
    int derivedValue;
};

DerivedClass::DerivedClass() : derivedValue(200) {
}

void DerivedClass::fn1() const {
    cout << "DerivedClass::fn1()，derivedValue = " << derivedValue << endl;
}

void DerivedClass::fn2() const {
    cout << "DerivedClass::fn2()，derivedValue = " << derivedValue << endl;
}

int main() {
    DerivedClass d;

    cout << "1) 用DerivedClass对象调用：" << endl;
    d.fn1();
    d.fn2();

    // 基类指针指向派生类对象：因为fn1、fn2不是虚函数，
    // 这里在编译期就绑定了BaseClass的版本（静态绑定）。
    BaseClass *pb = &d;
    cout << endl << "2) 用BaseClass指针调用：" << endl;
    pb->fn1();
    pb->fn2();

    // 派生类指针：编译期绑定到DerivedClass的版本。
    DerivedClass *pd = &d;
    cout << endl << "3) 用DerivedClass指针调用：" << endl;
    pd->fn1();
    pd->fn2();

    // 运行结果说明：
    //   1)、3) 调用的是DerivedClass::fn1/fn2；
    //   2) 调用的却是BaseClass::fn1/fn2，因为函数不是虚函数，
    //      调用哪一个只取决于指针的静态类型，与对象的真实类型无关。
    // 想让基类指针调用派生类的版本（多态），需要把BaseClass中的
    // fn1()、fn2()声明为virtual,2) 输出的就是DerivedClass::fn1()/fn2()了。

    return 0;
}
