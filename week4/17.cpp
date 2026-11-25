#include <iostream>

using namespace std;
//     int *p;    p 只声明了，没有初始化，是一个“野指针”，
//            它里面存放的是栈上的随机垃圾值，指向哪块内存完全不确定；
//     *p = 9;   向这个随机地址写 9，属于“未定义行为”：
//              轻则悄悄覆盖掉别的变量或程序数据，重则访问到非法地址，
//                程序直接崩溃（非法内存访问）。
//   后面的 cout << *p 同样是在读一块不属于自己的内存，依旧未定义。
//   对策：指针在使用前必须让它指向一块确实属于自己的、可写的内存——
//         要么指向一个已定义的变量，要么用 new 申请，并记得释放。
//   把下面的 0 改成 1 可以编译运行原程序，亲自体会一下后果。
#if 0
int main() {
    int *p;
    *p = 9;

    cout << "the value at p:" << *p;

    return 0;
}
#endif

int main() {
    // 改正：让指针指向一个已经存在的变量
    int value = 0;
    int *p = &value;  // p 指向 value，指向的内存在此确实有效

    *p = 9;
    cout << "the value at p:" << *p << endl;
    cout << "value = " << value << endl;
    return 0;
}
