#include <iostream>

using namespace std;
//问题:
//   fn1 中用 new 申请的 int 一直没有人 delete；p 只是函数的局部变量，
//   函数返回后 p 本身被销毁，堆上那块内存的地址就再也找不到了，
//   这块内存既不能被使用、也不能被释放，只能等程序结束时由系统收回。
//   另外 return *p 返回的是“值 5”，并不是指针，所以调用者也无法替它释放。
#if 0
int fn1() {
    int *p = new int(5);
    return *p;
}

int main() {
    int a = fn1();
    cout << "the value of a is:" << a;
    return 0;
}
#endif

// 改正：先把值取出来，再 delete，最后把指针置空。
int fn1() {
    int *p = new int(5);

    int result = *p;  // 先保存要返回的值
    delete p;         // 用完立即释放，避免内存泄漏
    p = 0;            // 指针置空，避免成为悬空指针

    return result;
}
int main() {
    int a = fn1();

    cout << "the value of a is:" << a << endl;

    return 0;
}
