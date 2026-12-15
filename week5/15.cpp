#include <iostream>

using namespace std;

// Base1、Base2都是Derived的基类（多重继承）。
// 内存布局：Derived对象开头是Base1子对象（int x，偏移0），
//           紧接着是Base2子对象（float y，偏移4），整个对象共8字节。

struct Base1 { int x; };
struct Base2 { float y; };
struct Derived : Base1, Base2 { };

//  原程序
// 运行结果：2 1.4013e-45
//   而不是预期的 “2 2”。
//
// 原因：
//   1. void *pv = pd; 中保存的是整个Derived对象的起始地址，
//      也就是Base1子对象的地址（偏移0）。
//   2. static_cast<Base2 *>(pv) 只是把同一个地址解释成Base2*，
//      并不会做“派生类指针→基类指针”时应有的地址调整。
//      如果写的是 static_cast<Base2 *>(pd)，编译器会把地址加4，
//      正确地指向Base2子对象。
//   3. 所以pb实际指向偏移0处，pb->y 读到的是int x（值为1）的
//      二进制位，按float解释就是 1.4013e-45（最小非规格化数）。
//   4. delete pb; 也是未定义行为：这里因为Base1恰好位于偏移0，
//      地址和new返回的地址相同，程序“碰巧”能跑完；
//      但通过Base2*删除对象时，Base2没有虚析构函数，
//      派生类部分不会被正确析构，换一种布局或编译器就可能崩溃、
//      造成堆损坏。
//
// 如何避免：
//   - 不要把指针转成void*再转回来，丢失了类型信息；
//   - 用 static_cast<Base2 *>(pd) 让编译器完成基类子对象的地址调整，
//     或者用 dynamic_cast 做带检查的转换；
//   - 删除时用new返回的原始指针（delete pd;）；
//   - 如果确实要通过基类指针delete，基类的析构函数必须是virtual。
//   把下面的0改成1可以编译运行原程序，观察它的输出。
#if 0
int main() {
    Derived *pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;
    void *pv = pd;
    Base2 *pb = static_cast<Base2 *>(pv);
    cout << pd->y << " " << pb->y << endl;
    delete pb;
    return 0;
}
#endif

int main() {
    Derived *pd = new Derived;
    pd->x = 1;
    pd->y = 2.0f;

    // 正确写法：由编译器自动把Derived*调整到Base2子对象的地址
    Base2 *pb = pd;

    // 现在两个指针访问的是同一个float成员，输出 2 2
    cout << pd->y << " " << pb->y << endl;

    // 用new返回的原始指针删除，类型和地址都与new时一致
    delete pd;
    pd = 0;

    return 0;
}
