# 模板

## 数学

### 高精度

## 数据结构

### 网格图

### 二维前缀和

```cpp
class MatrixSum {
private:
    vector<vector<int>> sum;
public:
    MatrixSum(vector<vector<int>> &matrix) {
        int m = matrix.size(), n = matrix[0].size();
        // 注意：如果 matrix[i][j] 范围很大，需要使用 long long
        sum = vector<vector<int>>(m + 1, vector<int>(n + 1));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                sum[i + 1][j + 1] = sum[i + 1][j] + sum[i][j + 1] - sum[i][j] + matrix[i][j];
            }
        }
    }
    // 返回左上角在 (r1,c1) 右下角在 (r2-1,c2-1) 的子矩阵元素和（类似前缀和的左闭右开）
    int query(int r1, int c1, int r2, int c2) {
        return sum[r2][c2] - sum[r2][c1] - sum[r1][c2] + sum[r1][c1];
    }

    // 如果你不习惯左闭右开，也可以这样写
    // 返回左上角在 (r1,c1) 右下角在 (r2,c2) 的子矩阵元素和
    int query2(int r1, int c1, int r2, int c2) {
        return sum[r2 + 1][c2 + 1] - sum[r2 + 1][c1] - sum[r1][c2 + 1] + sum[r1][c1];
    }
};
```

### 二维差分

![二维差分](https://pic.leetcode.cn/1702439895-HZofag-LC2132-c.png)

```cpp

```

### 字典树

```cpp
struct Node {
    Node* son[26]{};
    bool end = false;
};

class Trie {
    Node* root = new Node();

    int find(string word) {
        Node* cur = root;
        for (char c : word) {
            c -= 'a';
            if (cur->son[c] == nullptr) { // 道不同，不相为谋
                return 0;
            }
            cur = cur->son[c];
        }
        // 走过同样的路（2=完全匹配，1=前缀匹配）
        return cur->end ? 2 : 1;
    }

    void destroy(Node* node) {
        if (node == nullptr) {
            return;
        }
        for (Node* son : node->son) {
            destroy(son);
        }
        delete node;
    }

public:
    ~Trie() {
        destroy(root);
    }

    void insert(string word) {
        Node* cur = root;
        for (char c : word) {
            c -= 'a';
            if (cur->son[c] == nullptr) { // 无路可走？
                cur->son[c] = new Node(); // new 出来！
            }
            cur = cur->son[c];
        }
        cur->end = true;
    }

    bool search(string word) {
        return find(word) == 2;
    }

    bool startsWith(string prefix) {
        return find(prefix) != 0;
    }
};
```

### 树状数组

```cpp
class NumArray {
private:
    vector<int> nums;
    vector<int> tree;

    int prefixSum(int i) {
        int s = 0;
        for (; i > 0; i &= i - 1) { // i -= i & -i 的另一种写法
            s += tree[i];
        }
        return s;
    }

public:
    NumArray(vector<int> &nums) : nums(nums), tree(nums.size() + 1) {
        for (int i = 1; i <= nums.size(); i++) {
            tree[i] += nums[i - 1];
            int nxt = i + (i & -i); // 下一个关键区间的右端点
            if (nxt <= nums.size()) {
                tree[nxt] += tree[i];
            }
        }
    }

    void update(int index, int val) {
        int delta = val - nums[index];
        nums[index] = val;
        for (int i = index + 1; i < tree.size(); i += i & -i) {
            tree[i] += delta;
        }
    }

    int sumRange(int left, int right) {
        return prefixSum(right + 1) - prefixSum(left);
    }
};
```

### 线段树

### 置换环

```cpp
#include <bits/stdc++.h>
using namespace std;

int minSwapsToSort(vector<int>& arr) {
    int n = arr.size();
    
    // Step 1: Pair each element with its original index
    vector<pair<int, int>> arrPos(n);
    for (int i = 0; i < n; i++)
        arrPos[i] = {arr[i], i};

    // Step 2: Sort the array by values to know the target positions
    sort(arrPos.begin(), arrPos.end());

    // Step 3: Traverse permutation cycles
    vector<bool> visited(n, false);
    int cycles = 0;

    for (int i = 0; i < n; i++) {
        // If element is already in the right place or already visited
        if (visited[i] || arrPos[i].second == i)
            continue;

        // Follow one cycle
        int j = i;
        while (!visited[j]) {
            visited[j] = true;
            j = arrPos[j].second;  // Move to next index in the cycle
        }
        cycles++;
    }

    // Step 4: Minimum swaps = n - number_of_cycles
    return n - cycles;
}

int main() {
    vector<int> arr = {5, 1, 3};
    cout << "Minimum swaps to sort: " << minSwapsToSort(arr) << endl;
    return 0;
}
```

### 离散化

```cpp
int n = arr.size();
    
    // Step 1: Pair each element with its original index
    vector<pair<int, int>> arrPos(n);
    for (int i = 0; i < n; i++)
        arrPos[i] = {arr[i], i};

    // Step 2: Sort the array by values to know the target positions
    sort(arrPos.begin(), arrPos.end());

```