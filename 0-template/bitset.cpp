#include <bitset>
#include <iostream>
using namespace std;

/*
operator[]：访问或修改某一位。

set()：将某一位或所有位设置为 1。

reset()：将某一位或所有位设置为 0。

flip()：翻转某一位或所有位。

count()：返回 1 的位数。

size()：返回 bitset 的大小（位数）。

test(): 检查某一位是否为 1。

any()：检查是否至少有一位为 1。

none()：检查是否没有位为 1。

all()：检查是否所有位都为 1。

to_ulong()：将 std::bitset 转换为 unsigned long。

to_ullong()：将 std::bitset 转换为 unsigned long long。

to_string()：将 std::bitset 转换为字符串。


*/

int main() {
    bitset<10> a(10);
    cout << a << endl;
    cout << a.size() << endl;
    cout << a.count() << endl;

    cout << a.test(1) << endl;

    cout << a[1] << endl;

    a.set(0);
    cout << a << endl;

    a.flip(1);
    cout << a << endl;

    a.reset(1);
    cout << a << endl;

    cout << a.to_ulong() << endl;
    cout << a.to_ullong() << endl;
    cout << a.to_string() << endl;
}