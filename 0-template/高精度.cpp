#include <iostream>
#include <vector>
using namespace std;

void print(const vector<int>& a) {
    for (int i = a.size() - 1; i >= 0; i--) cout << a[i];
    cout << endl;
}

// C = A + B, 其中A >= 0, B >= 0
vector<int> add(vector<int>& A, vector<int>& B) {
    // 保证A是较长的数，简化后续处理
    if (A.size() < B.size()) return add(B, A);

    vector<int> C;  // 存储结果
    int t = 0;      // 进位标志，初始为0

    for (int i = 0; i < A.size(); i++) {
        t += A[i];                    // 加上A的当前位
        if (i < B.size()) t += B[i];  // 如果B还有位数，加上B的当前位
        C.push_back(t % 10);          // 取个位作为结果位
        t /= 10;                      // 保留进位（0或1）
    }
    if (t) C.push_back(t);  // 处理最高位可能的进位

    return C;
}

// C = A - B, 满足 A >= B, A >= 0, B >= 0
vector<int> sub(vector<int>& A, vector<int>& B) {
    vector<int> C;  // 存储结果
    int t = 0;      // 借位标志，初始为0

    for (int i = 0; i < A.size(); i++) {
        t = A[i] - t;                 // 先减去借位
        if (i < B.size()) t -= B[i];  // 如果B还有位数，减去B的当前位
        // 处理当前位的值（保证非负）
        C.push_back((t + 10) % 10);
        // 更新借位
        if (t < 0)
            t = 1;  // 需要借位
        else
            t = 0;  // 无需借位
    }
    // 去除前导零（例如 123-120 = 003 → 3）
    while (C.size() > 1 && C.back() == 0) C.pop_back();

    return C;
}

int main() {
    vector<int> a = {1, 2, 3};
    vector<int> b = {4, 5, 6};
    vector<int> c = add(a, b);
    vector<int> d = sub(b, a);
    print(a);
    print(b);
    print(c);
    print(d);
    return 0;
}