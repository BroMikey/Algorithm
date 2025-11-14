#include <bits/stdc++.h>
using namespace std;

// 最大公约数
int gcd(int a /*短边*/, int b /*长边*/) {
    // 短边是余数, 当余数为 0 时退出
    while (a) {
        int t = a;
        a = b % a;
        b = t;
    }
    // 返回的是最后的可以将 b 整除的短边a,但是a数值改变, 返回b(存储的是最后的a)
    return b;
}

// 最小公倍数
int lcm(int a, int b) {
    return a / gcd(a, b) * b;
    // 注意：a / gcd(a, b) * b 可能会溢出，所以先除后乘
}

// 快速幂
long long pow_mod(long long a, long long b, int p) {
    // 求 a^b % p
    long long res = 1;
    while (b) {
        if (b & 1) {
            res = 1ll * res * a % p;
        }
        a = 1ll * a * a % p;
        b >>= 1;
    }
    return res;
}

int main() {
    int gcda = 2, gcdb = 7;
    printf("gcd: %d\n", gcd(gcda, gcdb));
    return 0;
}