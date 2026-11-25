#include <iostream>

using namespace std;
// 原因分析：
//   1. reinterpret_cast<double *>(&arr[0]) 不做任何数值转换，
//      只是把 arr[0] 的地址“硬说成”是 double 的地址，p 仍然指向数组开头。
//   2. int 占 4 个字节，double 占 8 个字节，而数组 arr 一共只有 12 个字节。
//      *p = 5 写入的是一个 8 字节的 double 值 5.0，
//      于是 arr[0]、arr[1] 这两块内存被一起改写——越界写入了。
//   3. double 5.0 的二进制表示是 0x40140000 00000000。
//      在小端机器上按字节存放，低 4 字节 0x00000000 落在 arr[0]，
//      高 4 字节 0x40140000 落在 arr[1]，
//      所以 arr[0] 变成 0，arr[1] 变成 0x40140000，即十进制的 1075052544，
//      arr[2] 没有被写到，仍然是 3。
// 如何避免：
//   - 不要用 reinterpret_cast 强行改变指针所指对象的类型；
//   - 需要什么类型就用什么类型的变量/数组，写入前用 sizeof 确认大小；
//   - 确实需要按字节拷贝时，用 memcpy 并严格限制字节数。
int main() {
    int arr[] = {1, 2, 3};
    double *p = reinterpret_cast<double *>(&arr[0]);
    *p = 5;  // 一次写入 8 个字节，越界覆盖了 arr[0] 和 arr[1]

    cout << arr[0] << " " << arr[1] << " " << arr[2] << endl;

    return 0;
}
