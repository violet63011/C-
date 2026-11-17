#include <iostream>
#include <string>

using namespace std;

// Cat类：用静态数据成员numOfCats记录当前存在的Cat对象数目。
class Cat {
public:
    explicit Cat(const string& catName = "无名猫");
    Cat(const Cat& other);
    ~Cat();

    static int getNumOfCats();  // 静态成员函数，读取numOfCats

    void show() const;

private:
    string name;
    static int numOfCats;  // 静态数据成员，为该类的所有对象共享
};

// 静态数据成员在类外定义并初始化。
int Cat::numOfCats = 0;

Cat::Cat(const string& catName) : name(catName) {
    ++numOfCats;  // 每创建一个对象，数目加1
}

// 复制构造也会产生一个新的个体，所以同样要计数。
Cat::Cat(const Cat& other) : name(other.name) {
    ++numOfCats;
}

Cat::~Cat() {
    --numOfCats;  // 对象被销毁，数目减1
}

int Cat::getNumOfCats() {
    return numOfCats;
}

void Cat::show() const {
    cout << "这只猫叫" << name << endl;
}

int main() {
    // 还没有对象时，也可以通过类名调用静态成员函数。
    cout << "程序开始时，Cat的个体数目：" << Cat::getNumOfCats() << endl;

    string firstName;
    string secondName;

    cout << "请输入第1只猫的名字：";
    cin >> firstName;

    Cat first(firstName);
    first.show();
    cout << "创建第1只猫后，个体数目：" << Cat::getNumOfCats() << endl;

    {
        cout << "请输入第2只猫的名字：";
        cin >> secondName;

        Cat second(secondName);
        second.show();

        Cat copy = first;  // 复制构造，个体数目再加1
        copy.show();
        cout << "内层作用域中，个体数目："
             << first.getNumOfCats() << endl;  // 通过对象也能调用静态成员函数
    }

    cout << "离开内层作用域后，个体数目：" << Cat::getNumOfCats() << endl;
    cout << "此时只有first还活着，程序结束时会自动销毁它。" << endl;

    return 0;
}
