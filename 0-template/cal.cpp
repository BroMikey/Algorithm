#include <bits/stdc++.h>

#include <cctype>

using namespace std;

// 多种情况
/*

*/

stack<int> nums;
stack<char> ops;

unordered_map<char, int> mp = {{'+', 1}, {'-', 1}, {'*', 1}, {'/', 1}};

void calc() {
    if (nums.empty() || nums.size() < 2) return;
    if (ops.empty()) return;
    int b = nums.top();
    nums.pop();
    int a = nums.top();
    nums.pop();
    char op = ops.top();
    ops.pop();
    int ans = 0;
    if (op == '+')
        ans = a + b;
    else if (op == '-')
        ans = a - b;
    else if (op == '*')
        ans = a * b;
    else if (op == '/')
        ans = a / b;
    nums.push(ans);
}

int cal(string s) {
    int n = s.size();
    nums.push(0);
    for (int i = 0; i < n; i++) {
        char c = s[i];
        if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            // 计算到最近的一个左括号为止
            while (!ops.empty()) {
                if (ops.top() != '(') {
                    calc();
                    // 没遇到前,一直计算括号内算式
                } else {
                    ops.pop();
                    break;
                }
            }
        } else {
            if (isdigit(c)) {
                int u = 0;
                int j = i;
                // 如果字符c是数字,连续取出数字整体(因为数字可能>10)
                while (j < n && isdigit(s[j])) u = u * 10 + s[j] - '0';
                nums.push(u);
                i = j - 1;
                // 退出循环时, s[j]不是数字,因此i = j - 1
            } else {
                // 为防止(内出现第一个c就是操作符,将(- (+改为(0- (0+
                if (i > 0 && s[i - 1] == '(' || s[i - 1] == '+' ||
                    s[i - 1] == '-') {
                    nums.push(0);
                }
                // 有一个新op入栈 :
                // nop < top 入栈
                // top >= nop 计算calc
                while (!ops.empty() && ops.top() != '(') {
                    char prev = ops.top();
                    if (mp[prev] >= mp[c]) {
                        calc();
                    } else {
                        break;
                    }
                }
                ops.push(c);
            }
        }
    }

    // 计算剩余nums 和ops
    while (!ops.empty()) calc();
    return nums.top();
}

int main() {
    string s;
    cin >> s;
    int res = cal(s);
    cout << res;
    return 0;
}