# 回溯问题

回溯模板

```cpp
/* 回溯算法框架 */
void backtrack(State *state, vector<Choice *> &choices, vector<State *> &res) {
    // 判断是否为解
    if (isSolution(state)) {
        // 记录解
        recordSolution(state, res);
        // 不再继续搜索
        return;
    }
    // 遍历所有选择
    for (Choice choice : choices) {
        // 剪枝：判断选择是否合法
        if (isValid(state, choice)) {
            // 尝试：做出选择，更新状态
            makeChoice(state, choice);
            backtrack(state, choices, res);
            // 回退：撤销选择，恢复到之前的状态
            undoChoice(state, choice);
        }
    }
}
```

**==画递归树!!!==**,**==画递归树!!!==**,**==画递归树!!!==**

**回溯三问示例**:

用一个path数组记录路径上的字母

- 当前操作? 枚举path[i]要填入的字母
- 子问题?构造字符串>=i的部分
- 下一个子问题?构造字符串>=i+1的部分

`dfs(i) -> dfs(i+1)`

## 回溯的剪枝

[93.ip](https://leetcode.cn/problems/restore-ip-addresses/solutions/366627/shou-hua-tu-jie-huan-yuan-dfs-hui-su-de-xi-jie-by-/?source=vscode)

```plaintext
有效 IP 地址 正好由四个整数（每个整数位于 0 到 255 之间组成
且不能含有前导 0），整数之间用 '.' 分隔。

    例如："0.1.2.201" 和 "192.168.1.1" 是 有效 IP 地址，
    但是 "0.011.255.245"、"192.168.1.312" 和 "192.168@1.1" 是 无效 IP 地址。

给定一个只包含数字的字符串 s ，用以表示一个 IP 地址，返回所有可能的有效 IP 地址
这些地址可以通过在 s 中插入 '.' 来形成。
你 不能 重新排序或删除 s 中的任何数字。你可以按 任何 顺序返回答案。
```

```cpp
class Solution {
  public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> ans, path;
        int n = s.length();
        function<void(int)> dfs = [&](int start) {
            if (start == n && path.size() == 4) {
                string str = path[0];
                for (int i = 1; i <= 3; i++) {
                    str += '.';
                    str += path[i];
                }
                ans.push_back(str);
                return;
            } else if (start < n && path.size() == 4) {
                // 当答案长度符合时,判断答案是否合理,不合理不加入ans
                return;
            }
            for (int len = 1; len <= 3; len++) {
                if (start >= n) {
                    // 当start >= n时,当前递归不合法
                    return;
                }
                if (len != 1 && s[start] == '0') {
                    // ip开头为0当且仅当len==1时合法,其余情况剪枝
                    return;
                    // 这里是return不是continue?这里不合法,其他长度的前导零不用判断了,肯定也不合法
                }
                string str = s.substr(start, len);
                if (len == 3 && atoi(str.c_str()) > 255)  // 不能大于255
                    return;
                    // 切割字符后,判断字符大小
                path.push_back(str);
                dfs(start + len);
                // 进入下一递归
                path.pop_back();
                // 恢复现场
            }
        };
        dfs(0);
        return ans;
    }
};
```

## 子集型回溯

两种思考方式:

### 选/不选(输入的角度)

对于输入的 nums，考虑每个 nums[i] 是选还是不选，由此组合出 $2^n$ 个不同的子集。

```mermaid
graph TD
    start([start]) --> A(("处理第0个元素 1"))
    A -->|不选| B(("处理第1个元素 2"))
    A -->|选| C(("处理第1个元素 2<br>当前子集: 1"))
    
    B -->|不选| D(("处理第2个元素 3"))
    B -->|选| E(("处理第2个元素 3<br>当前子集: 2"))
    
    C -->|不选| F(("处理第2个元素 3<br>当前子集: 1"))
    C -->|选| G(("处理第2个元素 3<br>当前子集: 1,2"))
    
    D -->|不选| H(("收集结果: ∅"))
    D -->|选| I(("收集结果: 3"))
    
    E -->|不选| J(("收集结果: 2"))
    E -->|选| K(("收集结果: 2,3"))
    
    F -->|不选| L(("收集结果: 1"))
    F -->|选| M(("收集结果: 1,3"))
    
    G -->|不选| N(("收集结果: 1,2"))
    G -->|选| O(("收集结果: 1,2,3"))

```

[78.子集](https://leetcode.cn/problems/subsets/description/)

```plaintext
给你一个整数数组 nums ，数组中的元素 互不相同 。返回该数组所有可能的（幂集）。

解集 不能 包含重复的子集。你可以按 任意顺序 返回解集。
```

```cpp
class Solution {
  public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> ans;
        int n = nums.size();
        vector<int> path;
        function<void(int)> dfs = [&](int i) {
            if(i == n){
                ans.push_back(path);
                return;
            }
            dfs(i + 1);
            
            path.push_back(nums[i]);
            dfs(i + 1);
            path.pop_back();
            // 恢复现场
        };
        dfs(0);
        return ans;
    }
};
```

[131.分割回文串](https://leetcode.cn/problems/palindrome-partitioning/description/)

```plaintext
给你一个字符串 s，请你将 s 分割成一些子串 ，使每个子串都是回文串。返回 s 所有可能的分割方案。
```

```cpp
class Solution {
    bool is_palindrome(const string s, int left, int right) {
        while (left < right) {
            if (s[left++] != s[right--]) {
                return false;
            }
        }
        return true;
    }

  public:
    vector<vector<string>> partition(string s) {
        vector<vector<string>> ans;
        vector<string> path;
        int n = s.length();
        function<void(int, int)> dfs = [&](int i, int start) {
            if (i == n) {
                ans.push_back(path);
                return;
            }
            // 当i=n-1时一定要选,到末尾了
            if (i < n - 1) dfs(i + 1, start);  // i i+1 之间不选

            if (is_palindrome(s, start, i)) {  // i i+1之间的逗号选
                path.push_back(s.substr(start, i - start + 1));
                dfs(i + 1, i + 1);
                path.pop_back();
            }
        };
        dfs(0, 0);
        return ans;
    }
};
```

### 枚举选哪个(答案的角度)

枚举子集（答案）的第一个数选谁，第二个数选谁，第三个数选谁，依此类推。

**回溯三问**:

- 当前操作?         枚举下一个下标j>=i的数字,加入path
- 子问题?           从下标>=i的数字中构造子集
- 下一个子问题?      从下标>=j+1的数字中构造子集

```mermaid
graph TD
    start(("开始")) --> dfs0["dfs(0)<br>path: &lsqb;&rsqb;"]
    
    %% 第一层选择（处理元素1）
    dfs0 --> push1["ans添加: &lsqb;&rsqb;"]
    dfs0 --> A1["循环 j=0→2"]
    A1 --> B1["选择nums[0]=1<br>path.push(1)"]
    B1 --> dfs1["dfs(1)<br>path: &lsqb;1&rsqb;"]
    
    %% 第二层选择（处理元素2）
    dfs1 --> push2["ans添加: &lsqb;1&rsqb;"]
    dfs1 --> A2["循环 j=1→2"]
    A2 --> B2["选择nums[1]=2<br>path.push(2)"]
    B2 --> dfs2["dfs(2)<br>path: &lsqb;1,2&rsqb;"]
    
    %% 第三层选择（处理元素3）
    dfs2 --> push3["ans添加: &lsqb;1,2&rsqb;"]
    dfs2 --> A3["循环 j=2→2"]
    A3 --> B3["选择nums[2]=3<br>path.push(3)"]
    B3 --> dfs3["dfs(3)<br>path: &lsqb;1,2,3&rsqb;"]
    
    %% 叶子节点
    dfs3 --> push4["ans添加: &lsqb;1,2,3&rsqb;"]
    dfs3 --> A4["循环 j=3→2<br>(终止)"]
    
    %% 回溯过程
    B3 --> pop3["path.pop()"]
    dfs2 --> pop2["path.pop()"]
    
    A3 --> C3["j=3不循环"]
    
    %% 第二层的其他分支
    A2 --> C2["j=2选择nums[2]=3<br>path.push(3)"]
    C2 --> dfs4["dfs(3)<br>path: &lsqb;1,3&rsqb;"]
    dfs4 --> push5["ans添加: &lsqb;1,3&rsqb;"]
    dfs4 --> A5["循环 j=3→2<br>(终止)"]
    C2 --> pop4["path.pop()"]
    
    %% 第一层的其他分支
    A1 --> C1["j=1选择nums[1]=2<br>path.push(2)"]
    C1 --> dfs5["dfs(2)<br>path: &lsqb;2&rsqb;"]
    dfs5 --> push6["ans添加: &lsqb;2&rsqb;"]
    dfs5 --> A6["循环 j=2→2"]
    A6 --> B6["选择nums[2]=3<br>path.push(3)"]
    B6 --> dfs6["dfs(3)<br>path: &lsqb;2,3&rsqb;"]
    dfs6 --> push7["ans添加: &lsqb;2,3&rsqb;"]
    dfs6 --> A7["循环 j=3→2<br>(终止)"]
    B6 --> pop5["path.pop()"]
    A6 --> C6["j=3不循环"]
    C1 --> pop6["path.pop()"]
    
    A1 --> D1["j=2选择nums[2]=3<br>path.push(3)"]
    D1 --> dfs7["dfs(3)<br>path: &lsqb;3&rsqb;"]
    dfs7 --> push8["ans添加: &lsqb;3&rsqb;"]
    dfs7 --> A8["循环 j=3→2<br>(终止)"]
    D1 --> pop7["path.pop()"]

    %% 最终结果汇总
    push1 --> result["最终结果:<br>&lsqb;&rsqb;, &lsqb;1&rsqb;, &lsqb;1,2&rsqb;, &lsqb;1,2,3&rsqb;,<br>&lsqb;1,3&rsqb;, &lsqb;2&rsqb;, &lsqb;2,3&rsqb;, &lsqb;3&rsqb;"]

```

[78.子集](https://leetcode.cn/problems/subsets/description/)

```plaintext
给你一个整数数组 nums ，数组中的元素 互不相同 。返回该数组所有可能的（幂集）。

解集 不能 包含重复的子集。你可以按 任意顺序 返回解集
```

```cpp
class Solution {
  public:
    vector<vector<int>> subsets(vector<int>& nums) {
        vector<vector<int>> ans;
        int n = nums.size();
        vector<int> path;
        function<void(int)> dfs = [&](int i) {
            ans.push_back(path);
            for (int j = i; j < n; j++) {
                path.push_back(nums[j]);
                dfs(j + 1);
                path.pop_back();
            }
        };
        dfs(0);
        return ans;
    }
};
```

[131.分割回文串](https://leetcode.cn/problems/palindrome-partitioning/description/)

```plaintext
给你一个字符串 s，请你将 s 分割成一些 ，使每个子串都是 。返回 s 所有可能的分割方案。
```

```cpp
public:
vector<vector<string>> partition(string s) {
    vector<vector<string>> ans;
    vector<string> path;
    int n = s.length();
    function<void(int)> dfs = [&](int i) {
        if (i == n) {
            ans.push_back(path);
            return;
        }
        for (int j = i; j < n; j++) {
            if (is_palindrome(s, i, j)) {
                path.push_back(s.substr(i, j - i + 1));
                dfs(j + 1);
                path.pop_back();
            }
        }
    };
    dfs(0);
    return ans;
}
```

[1239.串联字符串的最大长度](https://leetcode.cn/problems/maximum-length-of-a-concatenated-string-with-unique-characters/solutions/834267/chuan-lian-zi-fu-chuan-de-zui-da-chang-d-g6gk/?source=vscode)

```plaintext
给定一个字符串数组 arr，字符串 s 是将 arr 的含有 不同字母 的 子序列 字符串 连接 所得的字符串。

请返回所有可行解 s 中最长长度。

子序列 是一种可以从另一个数组派生而来的数组，通过删除某些元素或不删除元素而不改变其余元素的顺序。

示例 1：
    输入：arr = ["un","iq","ue"]
    输出：4
    解释：所有可能的串联组合是：
    - ""
    - "un"
    - "iq"
    - "ue"
    - "uniq" ("un" + "iq")
    - "ique" ("iq" + "ue")
    最大长度为 4。

```

```cpp
class Solution {
  public:
    int maxLength(vector<string>& arr) {
        vector<int> masks;
        for (string& s : arr) {
            int mask = 0;
            for (char ch : s) {
                ch -= 'a';
                if ((mask >> ch) & 1) {
                    mask = 0;
                    break;
                }
                mask |= 1 << ch;
            }
            if (mask > 0) {
                masks.push_back(mask);
            }
        }
        /*
        int ans = 0;
        function<void(int, int)> backtrack = [&](int pos, int mask) {
            if (pos == masks.size()) {
                ans = max(ans, __builtin_popcount(mask));
                return;
            }
            if ((mask & masks[pos]) == 0) { // mask 和 masks[pos] 无公共元素
                backtrack(pos + 1, mask | masks[pos]);
            }
            backtrack(pos + 1, mask);
        };
        backtrack(0, 0);
        return ans;
        */
        int ans = 0;
        // last: 上一次选择的字符串索引，初始为-1表示还未选择任何字符串
        // mask: 当前已选择字符串的字符掩码
        function<void(int, int)> backtrack = [&](int last, int mask) {
            ans = max(ans, __builtin_popcount(mask));

            // 从last+1开始枚举所有可能的选择
            for (int i = last + 1; i < masks.size(); ++i) {
                if ((mask & masks[i]) == 0) {
                    backtrack(i, mask | masks[i]);
                }
            }
        };

        backtrack(-1, 0);  // 初始状态：未选择任何字符串
        return ans;
    }
};
```

## 划分型回溯

## 组合型回溯

## 排列型回溯
