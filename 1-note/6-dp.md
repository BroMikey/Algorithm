# 动态规划

思考过程

- 思考回溯怎么写!!!(选或不选/选哪个)

  - 入口和返回参数
  - 递归到哪里
  - 递归和边界和入口

- 改成记忆化搜索: **删除递的过程,只留下归的过程**,如果 dfs 是 0->n,那么 dp 就是 n->0
- 1:1 翻译为 dp: 翻译过程,为了防止负数下标,可以将**下标同时+一个数**,同时返回时也要加相同值,dp 数组也要对应开大相同值
- 问：在 1:1 翻译的过程中，如何根据记忆化搜索，**确定递推数组（DP 数组）的大小**？为什么有时候要开 n+1 大小的数组，有时候要开 n+2 大小的数组？

  ```plaintext
  答：看记忆化搜索的参数的范围（最小值和最大值）。
  例如 i 最小是 −1（**递归边界**也算），最大是 n−1（**递归入口**），那么一共有 n+1 个不同的 i，就需要开 n+1 大小的 DP 数组。
  如果 i 最小是 −2，最大是 n−1，一共有 n+2 个不同的 i，就需要开 n+2 大小的 DP 数组。
  ```

  - dfs->f
  - 递归->循环
  - 递归边界->数组初始值

==**易误点**==:

- 记忆化搜索时数组空间开小了/f 数组开小
- f 数组未插入边界,导致负数索引
- f 数组初始化错误/不完全
- 递归/遍历顺序不正确,重新思考问题

```cpp
class Solution {
  public:
    int findTargetSumWays(vectora<int>& nums, int target) {
        int s = reduce(nums.begin(), nums.end()) - abs(target);
        if (s < 0 || s % 2) return 0;
        int m = s / 2, n = nums.size();
        vector f(n + 1, vector<int>(m + 1, 0));// 0->n
        // 初始化为n+1,m+1是因为下面避免负数下标时
        f[0][0] = 1;
        // 这里为什么初始化f[0][1]为1 -> 下面回溯代码中递归的边界条件已经显示出了
        for (int i = 0; i < n; i++) {
            for (int c = 0; c <= m; c++) {
                if (c < nums[i]) {
                    f[i + 1][c] = f[i][c];
                    // 下面递归代码的1:1翻译, 同时为了避免负数下标,将下标都+1
                } else {
                    f[i + 1][c] = f[i][c - nums[i]] + f[i][c];
                }
            }
        }
        return f[n][m];
        // vector<vector<int>> memo(n, vector(m + 1, -1));
        // function<int(int, int)> dfs = [&](int i, int c) -> int {
        //     if (i < 0) return c == 0;
        //     int& ret = memo[i][c];
        //     if (ret != -1) {
        //         return ret;
        //     }
        //     if (c < nums[i]) {
        //         return dfs(i - 1, c);
        //     }
        //     return dfs(i - 1, c - nums[i]) + dfs(i - 1, c);
        // };
        // return dfs(n - 1, m);
    }
};
```

```cpp
int minCostClimbingStairs(vector<int>& cost) {
    // 回溯
    /*
    int n = cost.size();
    function<int(int)> dfs = [&](int i) -> int {
        if (i <= 1) {  // 递归边界
            return 0;
        }
        return min(dfs(i - 1) + cost[i - 1], dfs(i - 2) + cost[i - 2]);
    };
    return dfs(n);
    */
    // 记忆化搜索
    /*
    int n = cost.size();
    vector<int> memo(n + 1, -1);
    function<int(int)> dfs = [&](int i) -> int {
        if (i <= 1) {  // 递归边界
        return 0;
        }
        int& ans = memo[i];
        if (ans != -1) {
            return ans;
        }
        return ans =
            min(dfs(i - 1) + cost[i - 1], dfs(i - 2) + cost[i - 2]);
    };
    return dfs(n);
    */
    // dp递归
    /*
    int n = cost.size();
    vector<int> dp(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        dp[i] = min(dp[i - 1] + cost[i - 1], dp[i - 2] + cost[i - 2]);
    }
    return dp[n];
    */
    // 空间优化
    int n = cost.size();
    int f0 = 0, f1 = 0;
    for (int i = 1; i < n; i++) {
        int new_F = min(f0 + cost[i - 1], f1 + cost[i]);
        f0 = f1;
        f1 = new_F;
    }
    return f1;
}
```

## 如何确认偏移后的递推公式?

一定要分析具体的状态转移过程! 比如一下这道题

[931.下降路径的最小和](https://leetcode.cn/problems/minimum-falling-path-sum/solutions/2341851/cong-di-gui-dao-di-tui-jiao-ni-yi-bu-bu-2cwkb/?source=vscode)

```plaintext
给你一个 n x n 的 方形 整数数组 matrix ，请你找出并返回通过 matrix 的下降路径 的 最小和 。

下降路径 可以从第一行中的任何元素开始，并从每一行中选择一个元素。
在下一行选择的元素和当前行所选元素最多相隔一列（即位于正下方或者沿对角线向左或者向右的第一个元素）。
具体来说，位置 (row, col) 的下一个元素应当是 (row + 1, col - 1)、(row + 1, col) 或者 (row + 1, col + 1) 。
```

1. 我们可以从插入边界的角度思考,注意记忆化搜索的边界,j<0 和 j>n,在数组最左列和最右列分别插入边界,注意,我们递归时,还是从 `(0, 0) 到(n-1, n-1)`的,因此除了插入的 f 数组中在使用下标时需要添加偏移,其他都不需要!
2. 这道题最后写出来的递推公式为 `f[r][c]=min(f[r−1][c−1],f[r−1][c],f[r−1][c+1])+matrix[r][c]`,可以看到如果从 `0->n-1`算,`r`和 `c`都可能越界,我们分析具体递归过程:

   们是从上往下算的,因此第一行是用来初始化的,r 从 1->n-1,范围可以包含,不会越界.

   其次是 `c`,`c`会 `+1,-1`,因此会有 `-1,n`的边界,`-1->n`,一共 `n+2`个,我们需要开 `n+2`的数组.

   然后是递推公式的变形,我们迭代还是从 `0->n-1`,不过在 f 数组中移位了因此只增加 f 数组的下标.

   最后是返回值的修改,可以想到,本应该返回 `*min_element(f[n-1].begin(), f[n-1].end())`,但是这道题有两个边界,`-1, n(对应下标为0, n+1)`,我们只需要遍历 `1->n+1`

```cpp
class Solution {
  public:
    int minFallingPathSum(vector<vector<int>>& matrix) {
        // int n = matrix.size();
        // vector memo(n, vector<int>(n, INT_MAX));
        // function<int(int, int)> dfs = [&](int i, int j) -> int {
        //     if (j < 0 || j > n) return INT_MAX;
        //     if (i == 0) return matrix[0][j];
        //     int& res = memo[i][j];
        //     if (res != INT_MAX) return res;
        //     return res = min(min(dfs(i - 1, j - 1), dfs(i - 1, j)),
        //                      dfs(i - 1, j + 1)) +
        //                  matrix[i][j];
        // };
        // int ans = INT_MAX;
        // for (int j = 0; j < n; j++) {
        //     ans = min(ans, dfs(n - 1, j));
        // }
        // return ans;

        int n = matrix.size(), ans = INT_MAX;
        vector f(n, vector<int>(n + 2, INT_MAX));  // 0->n+1
        for (int j = 0; j < n; j++) {
            f[0][j + 1] = matrix[0][j];
        }
        for (int i = 1; i < n; i++) {
            for (int j = 0; j < n; j++) {
                f[i][j + 1] =
                    min(min(f[i - 1][j], f[i - 1][j + 1]), f[i - 1][j + 2]) +
                    matrix[i][j];
            }
        }
        return *min_element(f[n - 1].begin() + 1, f[n - 1].begin() + n + 1);
    }
};
```

## 如何确认 dp 的初始化?

1:1 翻译记忆化搜索的边界! [3393.统计异或值为给定值的路径数目](https://leetcode.cn/problems/count-paths-with-the-given-xor-value/solutions/3026905/wang-ge-tu-dpcong-ji-yi-hua-sou-suo-dao-k1bpm/?source=vscode)

```cpp
给你一个大小为 m x n 的二维整数数组 grid 和一个整数 k 。

你的任务是统计满足以下 条件 且从左上格子 (0, 0) 出发到达右下格子 (m - 1, n - 1) 的路径数目：

每一步你可以向右或者向下走，也就是如果格子存在的话，可以从格子 (i, j) 走到格子 (i, j + 1) 或者格子 (i + 1, j) 。
路径上经过的所有数字 XOR 异或值必须 等于 k 。
请你返回满足上述条件的路径总数。

由于答案可能很大，请你将答案对 109 + 7 取余 后返回。
```

```cpp
class Solution {
    const int MOD = 1e9 + 7;

  public:
    int countPathsWithXorValue(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        vector memo(m, vector<int>(n, 0));
        function<int(int, int, int)> dfs = [&](int i, int j, int s) -> int {
            if (i < 0 || j < 0) return 0;
            s ^= grid[i][j];
            if (i == 0 && j == 0) {
                return s == k;
            }
            int& res = memo[i][j];
            if (res != 0) return res;
            return res = dfs(i - 1, j, s) + dfs(i, j - 1, s);
        };
        return dfs(m - 1, n - 1, 0);
    }
};
```

```cpp
class Solution {
    const int MOD = 1e9 + 7;

  public:
    int countPathsWithXorValue(vector<vector<int>>& grid, int k) {
        int m = grid.size(), n = grid[0].size();
        int mx = 0;
        for (auto& row : grid) {
            mx = max(mx, ranges::max(row));
        }
        int u = 1 << __bit_width((unsigned)mx);
        if (k >= u) {
            return 0;
        }
        if (k >= u) return 0;
        vector f(m + 1, vector(n + 1, vector<int>(u, 0)));
        f[0][1][0] = 1;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int val = grid[i][j];
                for (int x = 0; x < u; x++) {
                    // 这里多了一个循环,思考🤔为什么
                    f[i + 1][j + 1][x] =
                        (f[i + 1][j][x ^ val] + f[i][j + 1][x ^ val]) % MOD;
                }
            }
        }
        return f[m][n][k];
    }
};
```

这里的初始化 `f[0][1][0] = 1`是从何而来?

正常我们翻译,初始化是根据记忆化搜索的边界来翻译的,这里翻译结果应该为
`f[0][0][grid[0][0]] = 1`, 由 `if(i == 0 && j == 0) return s==k;`而来.
不过,我们网格图的最左上角(0, 0)位置是不需要进行处理的, 如果我们按照正常翻译来初始化,那么需要对(0, 0)位置进行特判,即添加 if(i == 0 && j == 0)不进行处理的特判,每次循环都进行判断会造成浪费.

因此这里思考如何不进行特判,在正常更新过程中初始化,在第三层 for 循环中,`i==0&&j==0`时,由于所有元素初始化为 0,可以将想要的初始化 `f[0][0][grid[0][0]] = 1`在正常更新中实现.

`f[1][1][x] = f[1][0][x^val] + f[0][1][x^val]`,其中 `x^val == 0`当且仅当 x==val 时满足,因此第三次 for 循环到 `x==val`时会将 `f[0][0][grid[0][0]] = 1`初始化(`grid[0][0] = x`).

相同处理可以在[64.最小路径和](https://leetcode.cn/problems/minimum-path-sum/solutions/3045828/jiao-ni-yi-bu-bu-si-kao-dpcong-ji-yi-hua-zfb2/)中见到

这道题最后从记忆化搜索翻译过来的时候,多了一个 for 循环,为什么?
状态表示方式不同

- 记忆化搜索中，`memo[i][j][x]`表示 "到达 `(i,j)`时异或结果为 x 的路径数"
- DP 中，`f[i][j][x]`表示同样的含义，但需要主动枚举所有可能的 x 值来完成状态转移

## 如何确认 dp 遍历的顺序?

[174.地下城游戏](https://leetcode.cn/problems/dungeon-game/description/)

这道题只能使用正序递归,倒序 dp? 为什么, 如何确认递归和 dp 的方向?

在使用 dfs 解决 dp 问题时, 我们在递中确认路径,在归中更新答案

- **倒序递归的问题是什么?**

  这道题从*倒序设计*, 我们一般设计为 dfs(i, j)为(i, j)到终点需要的最少生命值, 然后当前格健康值由左边和上面转移, 返回值为从开始到当前隔需要的生命值.

  ==问题来了==, 对于这道题,我们可以使用递归的递的过程确认路径

  *如何在归中更新答案呢*?即返回值设置为:对左边和上面答案取 min 再算上当前生命值,作为当前节点到终点的最少生命值,答案是错误的! 因为生命值是会增加的! 我们得到的只能是路径上最小的生命值.比如以下例子

  ```plaintext
  1  -3  3
  0  -2  0
  -3 -3 -3
  这个例子中如果只看走到格子 (1,2) 的结果的话，
  肯定是 下 -> 右 -> 右 最好，因为这样初始生命只需要 2 就够了。
  而另一条路 右 -> 右 -> 下 则需要初始生命 3 。

  但是如果继续走到格子 (2,2) ，那么最优方向一定是从 (1,2) 过来（另一个方向负数太多）。
  但是到 (1,2) 的最优路线保存的是 下 -> 右 -> 右 这一条，走到终点总和是 -4 ，初始所需最小生命增大为 5 。
  而另一条原本不怎么好的路线 右 -> 右 -> 下 总和是 -2 ，初始所需最小生命 3 ，所以仍然保持不变。
  这样看来原本不好的路线在最后的结果里是可能会变好的，所以不好保存下来直接递推。

  ```

- **使用正序递归如何设计子问题?**

  正确状态：`dp[i][j]` = 进入 (i,j) 时所需最小生命。

  递推：`dp[i][j] = max(1, min(dp[i+1][j], dp[i][j+1]) - dungeon[i][j])`，边界 `dp[m-1][n-1] = max(1, 1 - dungeon[m-1][n-1])`。跟 1 取最大,表示当前节点如果是负数就取`1+abs(dungeon[m-1][n-1]`),如果是正数就取 1

  实现：带记忆化的正序递归（`dfs(0,0)`）或自底向上的倒序遍历都可。

- **从正序 dp 中直接推导**: 如果按照从左上往右下的顺序进行动态规划，对于每一条路径，我们需要同时记录两个值。第一个是「从出发点到当前点的路径和」，第二个是「从出发点到当前点所需的最小初始值」
  于是我们考虑从右下往左上进行动态规划。令 `dp[i][j]` 表示从坐标 (i,j) 到终点所需的最小初始值。换句话说，当我们到达坐标 (i,j) 时，如果此时我们的路径和不小于 `dp[i][j]`，我们就能到达终点。

```cpp
/* 恶魔们抓住了公主并将她关在了地下城 dungeon 的 右下角 。地下城是由 m x n
 * 个房间组成的二维网格。我们英勇的骑士最初被安置在 左上角
 * 的房间里，他必须穿过地下城并通过对抗恶魔来拯救公主。
 *
 * 骑士的初始健康点数为一个正整数。如果他的健康点数在某一时刻降至 0
 * 或以下，他会立即死亡。
 *
 * 有些房间由恶魔守卫，因此骑士在进入这些房间时会失去健康点数（若房间里的值为负整数，则表示骑士将损失健康点数）；其他房间要么是空的（房间里的值为
 * 0），要么包含增加骑士健康点数的魔法球（若房间里的值为正整数，则表示骑士将增加健康点数）。
 *
 * 为了尽快解救公主，骑士决定每次只 向右 或 向下 移动一步。
 *
 * 返回确保骑士能够拯救到公主所需的最低初始健康点数。
 *
 * 注意：任何房间都可能对骑士的健康点数造成威胁，也可能增加骑士的健康点数，包括骑士进入的左上角房间以及公主被监禁的右下角房间。
 * 示例 1：
 *
 * 输入：dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
 * 输出：7
 * 解释：如果骑士遵循最佳路径：右 -> 右 -> 下 -> 下 ，则骑士的初始健康点数至少为
 * 7 。

 *
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        // int m = dungeon.size(), n = dungeon[0].size();
        // vector memo(m, vector<int>(n, 0));
        // auto dfs = [&](this auto&& dfs, int i, int j) -> int {
        //     if (i >= m || j >= n) {
        //         return INT_MAX;
        //     }
        //     int& res = memo[i][j];
        //     if (res != 0) return res;
        //     if (i == m - 1 && j == n - 1) {
        //         return res = max(1 - dungeon[i][j], 1);
        //     }
        //     return res = max(min(dfs(i + 1, j), dfs(i, j + 1)) -
        //     dungeon[i][j],
        //                      1);
        // };
        // return dfs(0, 0);
        int m = dungeon.size(), n = dungeon[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, INT_MAX));
        dp[m][n - 1] = dp[m - 1][n] = 1;
        for (int i = m - 1; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                dp[i][j] =
                    max(min(dp[i + 1][j], dp[i][j + 1]) - dungeon[i][j], 1);
            }
        }
        return dp[0][0];
    }
};
```

## 打家劫舍

### 打家劫舍题

```cpp
class Solution {
  public:
    int rob(vector<int>& nums) {
        // 递归

        // int n = nums.size();
        // function<int(int)> dfs = [&](int i) -> int {
        //     if (i < 0) return 0;
        //     return max(nums[i] + dfs(i - 2), dfs(i - 1));
        // };
        // return dfs(n - 1);

        // 记忆化搜索
        // int n = nums.size();
        // vector<int> memo(n, -1);
        // function<int(int)> dfs = [&](int i) -> int {
        //     if (i < 0) return 0;
        //     int& res = memo[i];
        //     if (res != -1) return res;
        //     return res = max(dfs(i - 2) + nums[i], dfs(i - 1));
        // };
        // return dfs(n - 1);

        // dp
        // int n = nums.size();
        // vector<int> dp(n + 2, 0);  // 0->n-1
        // for (int i = 0; i < n; i++) {
        //     dp[i + 2] = max(dp[i] + nums[i], dp[i + 1]);
        // }
        // return dp[n + 1];

        // 空间优化
        int n = nums.size();
        int f0 = 0, f1 = 0;
        for (int i = 0; i < n; i++) {
            int new_f = max(f0 + nums[i], f1);
            f0 = f1;
            f1 = new_f;
        }
        return f1;
    }
};
```

### 值域打家劫舍

删除当前元素,会同时删除相邻元素

例如[740.删除并获得点数](https://leetcode.cn/problems/delete-and-earn/solutions/3061028/zhi-yu-da-jia-jie-she-pythonjavaccgojsru-e5gg/?source=vscode)

```plaintext
给你一个整数数组 nums ，你可以对它进行一些操作。

每次操作中，选择任意一个 nums[i] ，删除它并获得 nums[i] 的点数。之后，你必须删除 所有 等于 nums[i] - 1 和 nums[i] + 1 的元素。

开始你拥有 0 个点数。返回你能通过这些操作获得的最大点数。
```

260
看示例 2，nums=[2,2,3,3,3,4]。如果我们选了一个等于 3 的数，那么所有等于 2 和等于 4 的数都被删除，也就是都不能选。选了一个 3 后，剩下的 3 可以继续选。所以如果要选 3，所有的 3 都要选。

这种「相邻数字不能都选」联想到 198.打家劫舍。

把 nums 转换成一个值域数组 a，其中 a[i] 表示 nums 中的等于 i 的元素之和。上面的例子中，a=[0,0,4,9,4]。因为 nums 中有 3 个 3，所以 a[3]=3+3+3=9。

计算数组 a 的 198.打家劫舍，即为答案。

```cpp
class Solution {
  public:
    int deleteAndEarn(vector<int>& nums) {
        int mx = *max_element(nums.begin(), nums.end());
        vector<int> a(mx + 1);
        for (auto num : nums) a[num] += num;
        vector<int> memo(mx + 1, -1);
        // function<int(int)> dfs = [&](int i) -> int {
        //     if (i < 0) return 0;
        //     int& res = memo[i];
        //     if (res != -1) {
        //         return res;
        //     }
        //     return res = max(dfs(i - 1), dfs(i - 2) + a[i]);
        // };
        // return dfs(mx);
        // vector<int> dp(mx, 0);
        int f0 = 0, f1 = 0;
        for (auto x : a) {
            int new_f = max(f0 + x, f1);
            f0 = f1;
            f1 = new_f;
        }
        return f1;
    }
};
```

## 最大子数组和/最大子字段和

---

模板[53.最大子数组和](https://leetcode.cn/problems/maximum-subarray/)

```cpp
class Solution {
  public:
    int maxSubArray(vector<int>& nums) {
        // int n = nums.size();
        // vector<int> memo(n, -1);  // 0->n-1
        // function<int(int)> dfs = [&](int i) -> int {
        //     if (i < 0) return 0;
        //     int& res = memo[i];
        //     if (res != -1) return res;
        //     return res = max(dfs(i - 1), 0) + nums[i];
        // };
        // int max_sum = INT_MIN;
        // for (int i = 0; i < n; i++) {
        //     max_sum = max(max_sum, dfs(i));
        //     printf("i:%d, max:%d\n", i, max_sum);
        // }
        // return max_sum;

        // vector<int> f(nums.size());
        // f[0] = nums[0];
        // int ans = f[0];
        // for (int i = 1; i < nums.size(); i++) {
        //     f[i] = max(f[i - 1], 0) + nums[i];
        //     ans = max(ans, f[i]);
        // }
        // // return *max_element(f.begin(), f.end());
        // return ans;

        int f = 0, ans = INT_MIN;
        for (int i = 0; i < nums.size(); i++) {
            f = max(f, 0) + nums[i];
            ans = max(ans, f);
        }
        return ans;
    }
};
```

---

变形[1749.任意子数组和的绝对值的最大值](https://leetcode.cn/problems/maximum-absolute-sum-of-any-subarray/)

152(同类型)

```markdown
让 x 的绝对值 ∣x∣ 尽量大，只有两种情况：

- 如果 x≥0，那么 x 越大越好，问题转化成 53. 最大子数组和。
- 如果 x<0，那么 x 越小，−x 就越大，问题转化成最小子数组和。

我们可以把最大子数组和与最小子数组和（的相反数）都算出来，二者取最大值，即为答案
```

对于类似的与**数字正负相关**的题型,都可以使用记录最大,最小的方法来避免负数影响判断的情况

**何时返回 f[n],何时返回 max(f[n])?**:
对于 f[i]的定义是,以 nums[i]结尾的子数组的最大和
若 f[i] 表示以 i 结尾的结果，求所有解的最大值 → max(f[0..n])
若 f[i] 表示前 i 项的整体最优，题目问完整解 → f[n]

## 网格图 dp

对于一些二维 DP（例如背包、最长公共子序列），如果把 DP 矩阵画出来，其实状态转移可以视作在网格图上的移动。

对于不同题型,需要注意是自顶而下还是自底而上

例如[120.三角形的最小路径和](https://leetcode.cn/problems/triangle/solutions/2997752/jiao-ni-yi-bu-bu-si-kao-dpcong-ji-yi-hua-42r2/?source=vscode)使用自顶而下的方法要简单的多

### 多一个约束,多一个参数

---

[3418. 机器人可以获得的最大金币数](https://leetcode.cn/problems/maximum-amount-of-money-robot-can-earn/solutions/3045103/wang-ge-tu-dp-by-endlesscheng-g96j/)

选或不选思想

```cpp
/*
给你一个 m x n 的网格。一个机器人从网格的左上角 (0, 0) 出发
目标是到达网格的右下角 (m - 1, n - 1)。在任意时刻，机器人只能向右或向下移动。

网格中的每个单元格包含一个值 coins[i][j]：

    如果 coins[i][j] >= 0，机器人可以获得该单元格的金币。
    如果 coins[i][j] < 0，机器人会遇到一个强盗，强盗会抢走该单元格数值的 绝对值 的金币。

机器人有一项特殊能力，可以在行程中 最多感化 2个单元格的强盗，
从而防止这些单元格的金币被抢走。

注意：机器人的总金币数可以是负数。

返回机器人在路径上可以获得的 最大金币数 。
*/
class Solution {
  public:
    int maximumAmount(vector<vector<int>>& coins) {
        // int m = coins.size(), n = coins[0].size();
        // vector memo(m, vector(n, array<int, 3>{INT_MIN, INT_MIN, INT_MIN}));
        // auto dfs = [&](this auto&& dfs, int i, int j, int k) -> int {
        //     if (i < 0 || j < 0) {
        //         return INT_MIN;
        //     }
        //     int x = coins[i][j];
        //     if (i == 0 && j == 0) {
        //         return memo[i][j][k] = k ? max(x, 0) : x;
        //     }
        //     int& res = memo[i][j][k];  // 注意这里是引用
        //     if (res != INT_MIN) {      // 之前计算过
        //         return res;
        //     }
        //     res = max(dfs(i - 1, j, k), dfs(i, j - 1, k)) + x;  // 选
        //     if (k && x < 0) {
        //         res = max(
        //             {res, dfs(i - 1, j, k - 1), dfs(i, j - 1, k - 1)});  //
        //             不选
        //     }
        //     return res;
        // };
        // return dfs(m - 1, n - 1, 2);

        int m = coins.size(), n = coins[0].size();
        vector f(m + 1, vector(n + 1, vector<int>(3, INT_MIN / 2)));
        f[0][1] = {0, 0, 0};
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                int x = coins[i][j];
                f[i + 1][j + 1][0] = max(f[i + 1][j][0], f[i][j + 1][0]) + x;
                f[i + 1][j + 1][1] =
                    max({f[i + 1][j][1] + x, f[i][j + 1][1] + x, f[i + 1][j][0],
                         f[i][j + 1][0]});
                f[i + 1][j + 1][2] =
                    max({f[i + 1][j][2] + x, f[i][j + 1][2] + x, f[i + 1][j][1],
                         f[i][j + 1][1]});
            }
        }
        return f[m][n][2];
    }
};

```

---

真的有人能想出来这题吗,注意两次 dp 是错误的!
[741.摘樱桃](https://leetcode.cn/problems/cherry-pickup/solutions/2766975/jiao-ni-yi-bu-bu-si-kao-dpcong-ji-yi-hua-ruue/)

```cpp
/* 给你一个 n x n 的网格 grid
 * ，代表一块樱桃地，每个格子由以下三种数字的一种来表示：
 *
 * 0 表示这个格子是空的，所以你可以穿过它。
 * 1 表示这个格子里装着一个樱桃，你可以摘到樱桃然后穿过它。
 * -1 表示这个格子里有荆棘，挡着你的路。
 *
 * 请你统计并返回：在遵守下列规则的情况下，能摘到的最多樱桃数：
 *
 * 从位置 (0, 0) 出发，最后到达 (n - 1, n - 1)
 * ，只能向下或向右走，并且只能穿越有效的格子（即只可以穿过值为 0 或者 1
 * 的格子）；
 * 当到达 (n - 1, n - 1) 后，你要继续走，直到返回到 (0, 0)
 * ，只能向上或向左走，并且只能穿越有效的格子；
 * 当你经过一个格子且这个格子包含一个樱桃时，你将摘到樱桃并且这个格子会变成空的（值变为
 * 0 ）； 如果在 (0, 0) 和 (n - 1, n - 1)
 * 之间不存在一条可经过的路径，则无法摘到任何一个樱桃。
 *
 * 示例 1：
 * 输入：grid = [[0,1,-1],[1,0,-1],[1,1,1]]
 * 输出：5
 * 解释：玩家从 (0, 0) 出发：向下、向下、向右、向右移动至 (2, 2) 。
 * 在这一次行程中捡到 4 个樱桃，矩阵变成 [[0,1,-1],[0,0,-1],[0,0,0]] 。
 * 然后，玩家向左、向上、向上、向左返回起点，再捡到 1 个樱桃。
 * 总共捡到 5 个樱桃，这是最大可能值。
 *
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    int cherryPickup(vector<vector<int>>& grid) {
        // int n = grid.size();
        // vector memo(n * 2 - 1,
        //             vector(n, vector<int>(n, -1)));  // -1 表示没有计算过
        // auto dfs = [&](this auto&& dfs, int t, int j, int k) -> int {
        //     // 不能出界，不能访问 -1 格子
        //     if (j < 0 || k < 0 || t < j || t < k || grid[t - j][j] < 0 ||
        //         grid[t - k][k] < 0) {
        //         return INT_MIN;
        //     }
        //     if (t == 0) {  // 此时 j = k = 0
        //         return grid[0][0];
        //     }
        //     int& res = memo[t][j][k];  // 注意这里是引用
        //     if (res != -1) {           // 之前计算过
        //         return res;
        //     }
        //     return res = max({dfs(t - 1, j, k), dfs(t - 1, j, k - 1),
        //                       dfs(t - 1, j - 1, k), dfs(t - 1, j - 1, k -
        //                       1)}) +
        //                  grid[t - j][j] + (k != j ? grid[t - k][k] : 0);
        // };
        // return max(dfs(n * 2 - 2, n - 1, n - 1), 0);
        int n = grid.size();
        vector f(n * 2 - 1, vector(n + 1, vector<int>(n + 1, INT_MIN)));
        f[0][1][1] = grid[0][0];
        for (int t = 1; t < n * 2 - 1; t++) {
            for (int j = max(t - n + 1, 0); j <= min(t, n - 1); j++) {
                if (grid[t - j][j] < 0) continue;
                for (int k = j; k <= min(t, n - 1); k++) {
                    if (grid[t - k][k] < 0) continue;
                    f[t][j + 1][k + 1] =
                        max({f[t - 1][j + 1][k + 1], f[t - 1][j + 1][k],
                             f[t - 1][j][k + 1], f[t - 1][j][k]}) +
                        grid[t - j][j] + (k != j ? grid[t - k][k] : 0);
                }
            }
        }
        return max(f[n * 2 - 2][n][n], 0);
    }
};
```

### 确认正向还是逆向->dp 方向的确认

在设计递归/记忆化搜索时：

> ✅ 优先选择 子问题之间有清晰传递逻辑的方向，尤其是：
>
> - 起点条件容易定义
> - 子状态组合逻辑简单
> - 边界处理自然

---

[174.地下城游戏](https://leetcode.cn/problems/dungeon-game/solutions/326171/di-xia-cheng-you-xi-by-leetcode-solution/?source=vscode)

```cpp
/*
 * 恶魔们抓住了公主并将她关在了地下城 dungeon 的 右下角 。地下城是由 m x n
 * 个房间组成的二维网格。我们英勇的骑士最初被安置在 左上角
 * 的房间里，他必须穿过地下城并通过对抗恶魔来拯救公主。
 *
 * 骑士的初始健康点数为一个正整数。如果他的健康点数在某一时刻降至 0
 * 或以下，他会立即死亡。
 *
 * 有些房间由恶魔守卫，因此骑士在进入这些房间时会失去健康点数（若房间里的值为负整数，则表示骑士将损失健康点数）；其他房间要么是空的（房间里的值为
 * 0），要么包含增加骑士健康点数的魔法球（若房间里的值为正整数，则表示骑士将增加健康点数）。
 *
 * 为了尽快解救公主，骑士决定每次只 向右 或 向下 移动一步。
 * 返回确保骑士能够拯救到公主所需的最低初始健康点数。

 * 注意：任何房间都可能对骑士的健康点数造成威胁，也可能增加骑士的健康点数，包括骑士进入的左上角房间以及公主被监禁的右下角房间。
 *
 * 示例 1：
 * 输入：dungeon = [[-2,-3,3],[-5,-10,1],[10,30,-5]]
 * 输出：7
 * 解释：如果骑士遵循最佳路径：右 -> 右 -> 下 -> 下 ，则骑士的初始健康点数至少为
 * 7 。
 */
class Solution {
  public:
    int calculateMinimumHP(vector<vector<int>>& dungeon) {
        // int m = dungeon.size(), n = dungeon[0].size();
        // vector memo(m, vector<int>(n, 0));
        // auto dfs = [&](this auto&& dfs, int i, int j) -> int {
        //     if (i >= m || j >= n) {
        //         return INT_MAX;
        //     }
        //     int& res = memo[i][j];
        //     if (res != 0) return res;
        //     if (i == m - 1 && j == n - 1) {
        //         return res = max(1 - dungeon[i][j], 1);
        //     }
        //     return res = max(min(dfs(i + 1, j), dfs(i, j + 1)) -
        //     dungeon[i][j], 1);
        // };
        // return dfs(0, 0);
        int m = dungeon.size(), n = dungeon[0].size();
        vector<vector<int>> dp(m + 1, vector<int>(n + 1, INT_MAX));
        dp[m][n - 1] = dp[m - 1][n] = 1;
        for (int i = m - 1; i >= 0; --i) {
            for (int j = n - 1; j >= 0; --j) {
                dp[i][j] =
                    max(min(dp[i + 1][j], dp[i][j + 1]) - dungeon[i][j], 1);
            }
        }
        return dp[0][0];
    }
};
```

一般来说,我们习惯从 `m-1,n-1`位置往 `0,0`位置递归,从 `0,0`往 `m-1,n-1`dp

- 从终点向起点走，递归函数的含义是：

  > “到达 (i, j) 时，起码需要多少初始生命值”。

  但你倒推的时候，不知道玩家是从哪个方向来的（因为可以是右边也可以是下边），而初始点 (0,0) 没有来源，不符合递归的设计原则（需要能从子问题组合而来）

- 从起点走起时，我们可以这样定义函数 dfs(i, j)：

  > 从位置 (i, j) 到达终点所需要的 最小血量。

  我们递归地选择走右或走下，取较小的那条路需要的血量，减去当前格子的值，再保证 ≥1

## 01-背包 & 完全背包

**01**:有 n 种物品，每种物品只有一个。每个物品有自己的重量和价值。有一个给定容量的背包，问这个背包最多能装的最大价值是多少。

**完全**:物品数量无限

---

写题时,注意到是背包问题后,应该想到是 01 还是完全!!!不要只顾着写 dfs,比如下面这道
[2787.将一个数字表示成幂的和的方案数],报错信息显示在第二个 return 上,我苦苦修改,结果最后才发现 x 不能重复选,这是一个 01 背包问题 🙃

```cpp
class Solution {
  public:
    int numberOfWays(int n, int x) {
        const int MOD = 1e9 + 7;
        // vector memo(n + 1, vector<int>(n + 1, -1));
        // function<int(int, int)> dfs = [&](int i, int c) -> int {
        //     if (i < 1) return c == 0;
        //     int& res = memo[i][c];
        //     if (res != -1) return res;
        //     if (c < pow(i, x)) {
        //         return dfs(i - 1, c) % MOD;
        //     }
        //     return res = (dfs(i - 1, c) + dfs(i - 1, c - pow(i, x))) % MOD;
        //     // 这里是dfs(i-1,c-pow); 是i-1! 因为每个数字只能选一次
        // };
        // return dfs(n, n) % MOD;

        vector f

    }
};
```

---

**问**:关于完全背包，有两种写法，一种是外层循环枚举物品，内层循环枚举体积；另一种是外层循环枚举体积，内层循环枚举物品。如何评价这两种写法的优劣？

答：两种写法都可以，但更推荐前者。外层循环枚举物品的写法，只会遍历物品数组一次；而内层循环枚举物品的写法，会遍历物品数组多次。从 cache 的角度分析，多次遍历数组会导致额外的 cache miss，带来额外的开销。所以虽然这两种写法的时间空间复杂度是一样的，但外层循环枚举物品的写法常数更小。

---

**多维 01b 背包**:同样使用回溯的"多一个约束,多一个变量原则"

[470.1 和 0](https://leetcode.cn/problems/ones-and-zeroes/description/?source=vscode)

```cpp
class Solution {
  public:
    int findMaxForm(vector<string>& strs, int m, int n) {
        // int count = strs.size();
        // vector<int> cnt0(count);
        // for (int i = 0; i < count; i++) {
        //     cnt0[i] = ranges::count(strs[i], '0');
        // }
        // vector memo(strs.size(), vector(m + 1, vector<int>(n + 1, -1)));
        // // -1 表示没有计算过
        // // dfs(size, m, n)
        // // 表示,剩余m个0和n个1可选的前i个元素元素最大的子集
        // function<int(int, int, int)> dfs = [&](int i, int j, int k) -> int {
        //     if (i < 0) {
        //         return 0;
        //     }
        //     int& res = memo[i][j][k];
        //     if (res != -1) return res;
        //     res = dfs(i - 1, j, k);
        //     int cnt1 = strs[i].size() - cnt0[i];
        //     if (j >= cnt0[i] && k >= cnt1) {
        //         res = max(res, dfs(i - 1, j - cnt0[i], k - cnt1) + 1);
        //     }
        //     return res;
        // };
        // return dfs(count - 1, m, n);

        // vector f(strs.size() + 1, vector(m + 1, vector<int>(n + 1)));
        // for (int i = 0; i < strs.size(); i++) {
        //     int cnt0 = ranges::count(strs[i], '0');
        //     int cnt1 = strs[i].size() - cnt0;
        //     for (int j = 0; j <= m; j++) {
        //         for (int k = 0; k <= n; k++) {
        //             if (j >= cnt0 && k >= cnt1) {
        //                 f[i + 1][j][k] =
        //                     max(f[i][j][k], f[i][j - cnt0][k - cnt1] + 1);

        //             } else {
        //                 f[i + 1][j][k] = f[i][j][k];
        //             }
        //         }
        //     }
        // }
        // return f[strs.size()][m][n];

        vector f(m + 1, vector<int>(n + 1));
        for (string& s : strs) {
            int cnt0 = ranges::count(s, '0');
            int cnt1 = s.size() - cnt0;
            for (int j = m; j >= cnt0; j--) {
                for (int k = n; k >= cnt1; k--) {
                    f[j][k] = max(f[j][k], f[j - cnt0][k - cnt1] + 1);
                }
            }// 思考为什么一定要倒序?
        }
        return f[m][n];
    }
};
```

## 可达性转移 + 枚举求最优

```cpp
/*
给你一个整数数组 rewardValues，长度为 n，代表奖励的值。

最初，你的总奖励 x 为 0，所有下标都是 未标记 的。你可以执行以下操作 任意次 ：

    从区间 [0, n - 1] 中选择一个 未标记 的下标 i。
    如果 rewardValues[i] 大于 你当前的总奖励 x，则将 rewardValues[i] 加到 x 上
    （即 x = x + rewardValues[i]），并 标记 下标 i。

以整数形式返回执行最优操作能够获得的 最大 总奖励。
*/
class Solution {
  public:
    int maxTotalReward(vector<int>& rewardValues) {
        // int n = rewardValues.size();
        // sort(rewardValues.begin(), rewardValues.end());
        // int mx = rewardValues[n - 1];
        // vector memo(n + 1, vector<int>(mx + 1, -1));
        // function<int(int, int)> dfs = [&](int i, int s) -> int {
        //     if (i >= n || s >= mx) return s;
        //     int& res = memo[i][s];
        //     if (res != -1) return res;
        //     if (rewardValues[i] > s) {
        //         res = dfs(i + 1, s + rewardValues[i]);
        //     }
        //     return res = max(res, dfs(i + 1, s));
        // };
        // return dfs(0, 0);

        // int n = rewardValues.size();
        // sort(rewardValues.begin(), rewardValues.end());
        // int mx = rewardValues.back();
        // // 定义dp[i][s]：从第i个元素开始选，当前总和为s时的最大结果
        // vector<vector<int>> dp(n + 1, vector<int>(mx + 1, 0));
        // // 从i = n-1倒推到0（自底向上）
        // for (int i = n - 1; i >= 0; --i) {
        //     int v = rewardValues[i];
        //     for (int s = 0; s <= mx; ++s) {
        //         // 不拿当前元素的结果
        //         int notTake = dp[i + 1][s];
        //         // 拿当前元素的结果（需满足v > s）
        //         int take =
        //             (v > s) ? (s + v >= mx
        //                            ? s + v
        //                            : dp[i + 1][s + v])  // 若超过mx，直接返回s+v
        //                     : -1;                       // 不可拿
        //         dp[i][s] = max(notTake, take);
        //     }
        // }
        // return dp[0][0];

        // int n = rewardValues.size();
        // sort(rewardValues.begin(), rewardValues.end());
        // // 最大奖励和不会超过所有 reward 的和
        // int maxSum = rewardValues.back() * 2 - 1;
        // // dp[i][s]: 前 i 个数能否组成奖励和为 s
        // vector<vector<bool>> dp(n + 1, vector<bool>(maxSum + 1, false));
        // dp[0][0] = true;
        // for (int i = 1; i <= n; i++) {
        //     int v = rewardValues[i - 1];
        //     for (int s = 0; s <= maxSum; s++) {
        //         // 不选第 i 个数
        //         dp[i][s] = dp[i - 1][s];
        //         // 尝试选第 i 个数：从之前的 s' 过来，必须满足 v > s'
        //         if (s >= v && dp[i - 1][s - v] && v > (s - v)) {
        //             dp[i][s] = true;
        //         }
        //     }
        // }
        // // 找最大可行的 s
        // for (int s = maxSum; s >= 0; s--) {
        //     if (dp[n][s]) return s;
        // }
        // return 0;

        int n = rewardValues.size();
        sort(rewardValues.begin(), rewardValues.end());
        int mx = rewardValues.back();

        // 一维DP优化：dp[s]表示当前累计奖励为s时的最大总奖励
        vector<bool> dp(mx * 2 + 1, false);  // 用bool标记可达状态，节省空间
        dp[0] = true;                        // 初始状态：累计奖励0是可达的

        for (int x : rewardValues) {
            // 倒序遍历：避免同一物品被多次选择
            for (int s = mx * 2; s >= 0; --s) {
                if (dp[s] && s < x) {  // 若状态s可达且可以选择当前奖励
                    dp[s + x] = true;
                }
            }
        }
        // 寻找最大的可达状态
        int max_reward = 0;
        for (int s = mx * 2; s >= 0; s--) {
            // if (dp[s]) max_reward = s;
            if (dp[s]) return s;
        }
        return max_reward;
    }
};
```

这里使用 bool 数组优化,一方面是 bool 数组使用空间大小更少,另一方面,对于更大数据量的要求,bool 数组更容易修改优化(参考题解中 bitset 优化)

不过,这也是一种解题方法,不失正确性.

## LCS

这里写一下代码的 Q&A

- 为什么要返回 `i+1 / j+1`
  > 因为 `i,j`是下标,返回的是长度(即删除需要的操作次数)
- 为什么 `s[i]!=t[j]`, 只遍历 `dfs(i-1,j),dfs(i,j-1)`,没有 `dfs(i-1,j-1)`
  > 因为遍历到 `dfs(i-1,j)`后,下次遍历会遍历到 `dfs(i-1,j-1)`

[72.编辑距离](https://leetcode.cn/problems/edit-distance/description/)

```cpp

/* 给你两个单词 word1 和 word2， 请返回将 word1 转换成 word2 所使用的最少操作数
 *  。
 * 你可以对一个单词进行如下三种操作：
 *
 * 插入一个字符
 * 删除一个字符
 * 替换一个字符
 *
 * 示例 1：
 *
 * 输入：word1 = "horse", word2 = "ros"
 * 输出：3
 * 解释：
 * horse -> rorse (将 'h' 替换为 'r')
 * rorse -> rose (删除 'r')
 * rose -> ros (删除 'e')
 *
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    int minDistance(string s, string t) {
        // i-1, j-1 相等
        // i-1, j删除  i, j-1插入  i-1, j-1替换
        // int n = s.length(), m = t.length();
        // vector memo(n, vector<int>(m, -1));
        // auto dfs = [&](this auto&& dfs, int i, int j) -> int {
        //     if (i < 0) return j + 1;
        //     if (j < 0) return i + 1;
        //     int& res = memo[i][j];
        //     if (res != -1) return res;
        //     if (s[i] == t[j]) {
        //         return res = dfs(i - 1, j - 1);
        //     }
        //     return res =
        //                min({dfs(i - 1, j - 1), dfs(i - 1, j), dfs(i, j - 1)})
        //                + 1;
        // };
        // return dfs(n - 1, m - 1);
        int n = s.length(), m = t.length();
        vector f(n + 1, vector<int>(m + 1, 0));
        for (int i = 0; i < m; i++) {
            f[0][i + 1] = i + 1;
        }
        for (int i = 0; i < n; i++) {
            f[i + 1][0] = i + 1;
            for (int j = 0; j < m; j++) {
                f[i + 1][j + 1] =
                    s[i] == t[j] ? f[i][j]
                                 : min({f[i][j], f[i][j + 1], f[i + 1][j]}) + 1;
            }
        }
        return f[n][m];
    }
};
```

[712.两个字符串的最小 ASCII 删除和](https://leetcode.cn/problems/minimum-ascii-delete-sum-for-two-strings/description/)

```cpp
/* 给定两个字符串s1 和 s2，返回
 * 使两个字符串相等所需删除字符的 ASCII 值的最小和 。
 *
 * 示例 1:
 * 输入: s1 = "sea", s2 = "eat"
 * 输出: 231
 * 解释: 在 "sea" 中删除 "s" 并将 "s" 的值(115)加入总和。
 * 在 "eat" 中删除 "t" 并将 116 加入总和。
 * 结束时，两个字符串相等，115 + 116 = 231 就是符合条件的最小和。
 *
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    int minimumDeleteSum(string s1, string s2) {
        // dfs(i, j)表示最小需要删除的字母ascii总和
        // int m = s1.length(), n = s2.length();
        // vector memo(m + 1, vector<int>(n + 1, -1));
        // auto dfs = [&](this auto&& dfs, int i, int j) -> int {
        //     if (i == 0 && j == 0) return 0;
        //     if (i < 0) return accumulate(s2.begin(), s2.begin() + j, 0);
        //     if (j < 0) return accumulate(s1.begin(), s1.begin() + i, 0);

        //     int& res = memo[i][j];
        //     if (res != -1) return res;
        //     if (s1[i] == s2[j]) {
        //         return res = dfs(i - 1, j - 1);
        //     }
        //     return res = min(dfs(i - 1, j) + s1[i], dfs(i, j - 1) + s2[j]);
        // };
        // return dfs(m - 1, n - 1);
        int m = s1.length(), n = s2.length();
        vector f(m + 1, vector<int>(n + 1, 0));
        for (int j = 0; j < n; j++)
            f[0][j + 1] = accumulate(s2.begin(), s2.begin() + j, 0);
        for (int i = 0; i < m; i++) {
            f[i + 1][0] = accumulate(s1.begin(), s1.begin() + i, 0);
            for (int j = 0; j < n; j++) {
                if (s1[i] == s2[j]) {
                    f[i + 1][j + 1] = f[i][j];
                } else {
                    f[i + 1][j + 1] =
                        min(f[i][j + 1] + s1[i], f[i + 1][j] + s2[j]);
                }
            }
        }
        return f[m][n];
    }
};
```

## LIS

==模板==

[300.最长递增子序列](https://leetcode.cn/problems/longest-increasing-subsequence/description/)

记得最后统计的时候, 计算以每个字符结尾的最长增长子序列,取最大值

- dp做法: f[i]表示 以第i个元素结尾的LIS长度, 遍历每个元素nums[i], 然后遍历<i的元素, 当nums[j] < nums[i], f[i] = max(f[j], f[i]);, 内层循环结束后f[i]++;
    ```cpp
    /*
    * 给你一个整数数组 nums ，找到其中最长严格递增子序列的长度。
    *
    * 子序列 是由数组派生而来的序列，删除（或不删除）数组中的元素而不改变其余元素的顺序。例如，[3,6,2,7]
    * 是数组 [0,3,1,6,2,2,7] 的子序列。
    *
    * 示例 1：
    *
    * 输入：nums = [10,9,2,5,3,7,101,18]
    * 输出：4
    * 解释：最长递增子序列是 [2,3,7,101]，因此长度为 4 。
    *
    *
    */
    class Solution {
    public:
        int lengthOfLIS(vector<int>& nums) {
            // int n = nums.size();
            // vector memo(n, 0);
            // auto dfs = [&](this auto&& dfs, int i) {
            //     int& res = memo[i];
            //     if (res > 0) {
            //         return res;
            //     }
            //     res = 0;
            //     for (int j = 0; j < i; j++) {
            //         if (nums[i] > nums[j]) res = max(res, dfs(j));
            //     }
            //     res++;
            //     return res;
            // };
            // int ans = 0;
            // for (int i = 0; i < n; i++) {
            //     ans = max(ans, dfs(i));
            // }
            // return ans;

            int n = nums.size();
            vector f(n, 0);
            for (int i = 0; i < n; i++) {
                f[i] = 0;
                for (int j = 0; j < i; j++) {
                    if (nums[i] > nums[j])
                        f[i] = max(f[i], f[j]);
                }
                f[i]++;
                // 另一种写法, 观察差异, 就明白上面这种写法了
                // f[i] = 1;// 初始化为1
                // for (int j = 0; j < i; j++) {
                //     if (nums[i] > nums[j])
                //         f[i] = max(f[i], f[j] + 1);// 这里要 +1
                // }
            }
            return ranges::max(f);
        }
    };
    ```
- 贪心做法: 让LIS的尾巴尽可能小. 数组g[i]表示长度为i + 1的LIS最小尾巴值
```cpp
// 严格递增-> >= lower_bound
// 非严格递增-> > upper_bound
class Solution {
public:
    int lengthOfLIS(vector<int>& nums) {
        vector<int> g;
        for (int x : nums) {
            auto it = ranges::lower_bound(g, x);
            if (it == g.end()) {
                g.push_back(x); // >=x 的 g[j] 不存在
            } else {
                *it = x; // 存在, 替换
            }
        }
        return g.size();
        // g数组并不是LIS, 只是维护最小尾巴的工具
    }
};
```

==记录最长的个数==:
[673.最长递增子序列的个数](https://leetcode.cn/problems/number-of-longest-increasing-subsequence/)

这道题属于上面这道题的扩展,如何在求解最长子序列的过程中,记录最长子序列的个数?

第一段注释展示的是正常求 LIS 的做法, 其中为什么这样求最长是错误的——忘记了 dp 数组的定义：以 `nums[i]`结尾的最长子序列的长度, 那么, 以 `nums[i]`结尾的最长子序列肯定不止一种情况, 因此漏加了很多.

这里我们需要添加一个 `count`数组, 用来记录以 `nums[i]`结尾的最长子序列的个数, 什么时候需要记录?

- 当 `f[j] > f[i]`时, 我们更新 `f[i]`,同时更新 `count[i] = count[j]`, 因为当前数组中的 `f[i]`有了更长的选择, 那么 `count[i]`的个数就应该和 `count[j]`的个数相同(每个以 `nums[j]`结尾的最长子序列都可以增加到 `nums[i]`结尾)
- 同时当 `f[j] == f[i]`时, 我们需要又遇到了相同长度的最长子序列, 我们需要将 `count[i]+=count[j]`

  > 比如 `[1,3,5,4,7]`这个数组,`i = 4`时,j 遍历 `0-3`,`f[j]`分别为 `1,2,3,3`,`count[j]`分别为 `1,1,1,1`(这里的 count[3]!=2, 代码角度来看,在最外层循环中判断需要 `nums[j]<nums[i]`,从定义角度,count[j]表示的是以 nums[j]结尾的最长子序列的个数)

  - 那么遍历到 `j = 2`时,我们会更新 `f[i] = f[j]`,并且 `count[i] = count[j]`
  - 当遍历到 `j = 3`时,更新 `count[i]+=count[j]`

```cpp
/*
 * 给定一个未排序的整数数组 nums ， 返回最长递增子序列的个数 。
 *
 * 注意 这个数列必须是 严格 递增的。
 *
 * 示例 1:
 *
 * 输入: [1,3,5,4,7]
 * 输出: 2
 * 解释: 有两个最长递增子序列，分别是 [1, 3, 4, 7] 和[1, 3, 5, 7]。
*/
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    int findNumberOfLIS(vector<int>& nums) {
        // int n = nums.size();
        // vector f(n, 0);
        // for (int i = 0; i < n; i++) {
        //     for (int j = 0; j < i; j++) {
        //         if (nums[j] < nums[i]) f[i] = max(f[i], f[j]);
        //     }
        //     f[i]++;
        // }
        // int mx = f[n - 1];
        // if (mx == n) return mx;
        // int ans = 0;
        // for (int i = mx; i < n; i++) {
        //     if (f[i] == mx) ans++;
        // }
        // return ans;
        int n = nums.size();
        if (n == 0) return 0;
        vector<int> f(n, 0);
        // f[i]表示以nums[i]结尾的最长递增子序列长度
        vector<int> count(n, 0);
        // count[i]表示以nums[i]结尾的最长递增子序列的个数
        int max_len = 1;  // 记录最长递增子序列的长度

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < i; ++j) {
                if (nums[j] < nums[i]) {  // 严格递增条件
                    if (f[j] > f[i]) {
                        f[i] = f[j];
                        count[i] = count[j];
                    } else if (f[j] == f[i]) {
                        count[i] += count[j];
                    }
                    // if (f[j] + 1 > f[i]) {
                    //     // 找到更长的子序列，更新长度和计数
                    //     f[i] = f[j] + 1;
                    //     count[i] = count[j];
                    // } else if (f[j] + 1 == f[i]) {
                    //     // 找到相同长度的子序列，累加计数
                    //     count[i] += count[j];
                    // }
                }
            }
            f[i]++;
            count[i] == 0 && (count[i] = 1);  // 无符合j则自身为1
            // 更新最长子序列的长度
            if (f[i] > max_len) {
                max_len = f[i];
            }
        }

        // 累加所有长度为max_len的子序列个数
        int ans = 0;
        for (int i = 0; i < n; ++i) {
            if (f[i] == max_len) {
                ans += count[i];
            }
        }
        return ans;
    }
};
```

==记录最长子序列==:

[368.最大整除子集](https://leetcode.cn/problems/largest-divisible-subset/solutions/?source=vscode)

这道题,我们遍历顺序是 0->n-1, 后面的数据会根据前面的更新, 如何记录最长的那一段子集?

再使用一个数组来记录, 当我们更新后面的数字时, 使用另一数组来记录当前 f 数组更新是从哪个下标来的,最后遍历添加到数组中即可

```cpp
/*
 * 给你一个由 无重复 正整数组成的集合 nums ，请你找出并返回其中最大的整除子集
 * answer ，子集中每一元素对 (answer[i], answer[j]) 都应当满足：
 * answer[i] % answer[j] == 0 ，或
 * answer[j] % answer[i] == 0
 * 如果存在多个有效解子集，返回其中任何一个均可。
 * 示例 1：
 *
 * 输入：nums = [1,2,3]
 * 输出：[1,2]
 * 解释：[1,3] 也会被视为正确答案。
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    vector<int> largestDivisibleSubset(vector<int>& nums) {
        ranges::sort(nums);
        int n = nums.size();
        vector f(n + 1, 0);
        vector from(n + 1, -1);
        // 这里要初始化为-1, 不然下面记录path时会无法退出循环
        int max_i = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (nums[i] % nums[j] == 0 && f[j] > f[i]) {
                    f[i] = f[j];
                    from[i] = j;  // 记录最佳转移来源
                }
            }
            f[i]++;
            if (f[i] > f[max_i]) {
                max_i = i;
            }
        }
        vector<int> path;
        for (int i = max_i; i >= 0; i = from[i]) {
            path.push_back(nums[i]);
        }
        return path;  // 不需要 reverse，任意顺序返回均可
    }
};
```

## 状态机 dp

==不限买卖==[122.买卖股票的最佳时机](https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-ii/description/)

拆割子问题: 第 5 天结束时能获得的最大利润 = 第 4 天结束能获得的最大利润 + 第五天的利润

抽象出

- 子问题: 从 0 到第 i 天结束时获得的最大利润
- 下一个子问题: 从 0 到第 i-1 结束时天获得的最大利润

定义一个状态,这道题定义 dfs(i,\*)为第 i 天**结束**时, 能获得的最大利润, 这一天分为持有和未持有两种情况, 对于第 i 天来说

- 第 i 天持有股票: 前一天卖出,这天买入转移而来(`收支-price[i]`); 前一天持有,这一天继续持有
- 第 i 天未持有股票: 前一天持有,这一天卖出(`收支+price[i]`); 前一天卖出,这一天买入

最后根据收支情况我们即可得出最大利润

```cpp
/*
 * 给你一个整数数组 prices ，其中 prices[i] 表示某支股票第 i 天的价格。
 *
 * 在每一天，你可以决定是否购买和/或出售股票。你在任何时候 最多 只能持有 一股
 * 股票。你也可以先购买，然后在 同一天 出售。
 *
 * 返回 你能获得的 最大 利润 。
 * 示例 1：
 *
 * 输入：prices = [7,1,5,3,6,4]
 * 输出：7
 * 解释：在第 2 天（股票价格 = 1）的时候买入，在第 3 天（股票价格 =
 * 5）的时候卖出, 这笔交易所能获得利润 = 5 - 1 = 4。 随后，在第 4 天（股票价格 =
 * 3）的时候买入，在第 5 天（股票价格 = 6）的时候卖出, 这笔交易所能获得利润 = 6
 * - 3 = 3。 最大总利润为 4 + 3 = 7 。
 *
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    int maxProfit(vector<int>& prices) {
        // 持有 -(+price[i])> 未持有
        //     <(-)-
        // int n = prices.size();
        // vector<array<int, 2>> memo(n, {-1, -1});  // -1 表示还没有计算过
        // auto dfs = [&](this auto&& dfs, int i, bool hold) -> int {
        //     if (i < 0) {
        //         return hold ? INT_MIN : 0;
        //     }
        //     int& res = memo[i][hold];  // 注意这里是引用
        //     if (res != -1) {
        //         return res;  // 之前计算过
        //     }
        //     if (hold) {
        //         return res =
        //                    max(dfs(i - 1, true), dfs(i - 1, false) -
        //                    prices[i]);
        //     }
        //     return res = max(dfs(i - 1, false), dfs(i - 1, true) +
        //     prices[i]);
        // };
        // return dfs(n - 1, false);

        int n = prices.size();
        vector f(n + 1, vector<int>(2, -1));
        f[0][1] = INT_MIN;
        for (int i = 0; i < n; i++) {
            f[i + 1][0] = max(f[i][0], f[i][1] + prices[i]);
            f[i + 1][1] = max(f[i][1], f[i][0] - prices[i]);
        }
        return f[n][0];
    }
};
```

---

**多一个约束,多一个状态**:
[3573.买卖股票的最佳时机-5](https://leetcode.cn/problems/best-time-to-buy-and-sell-stock-v/)

```mermaid
stateDiagram-v2
    [*] --> S0: 初始状态（未持有股票）

    S0: 未持有股票
    S1: 持有股票（普通交易中）
    S2: 做空（做空交易中）

    % 状态保持不变的转移
    S0 --> S0: 不操作（保持未持有状态）
    S1 --> S1: 不操作（继续持有股票）
    S2 --> S2: 不操作（继续做空）

    % 从持有股票转为未持有（完成普通交易）
    S1 --> S0: 卖出股票（获利=当前价-买入价，不消耗交易次数）

    % 从做空转为未持有（完成做空交易）
    S2 --> S0: 买回股票（获利=卖出价-当前价，不消耗交易次数）

    % 从未持有转为持有（开始普通交易）
    S0 --> S1: 买入股票（花费=当前价，消耗1次交易次数）

    % 从未持有转为做空（开始做空交易）
    S0 --> S2: 卖出股票（收入=当前价，消耗1次交易次数）

```

```cpp
/*
 * 给你一个整数数组 prices，其中 prices[i] 是第 i
 * 天股票的价格（美元），以及一个整数 k。
 *
 * 你最多可以进行 k 笔交易，每笔交易可以是以下任一类型：
 *
 * 普通交易：在第 i 天买入，然后在之后的第 j 天卖出，其中 i < j。你的利润是
 * prices[j] - prices[i]。
 *
 * 做空交易：在第 i 天卖出，然后在之后的第 j 天买回，其中 i < j。你的利润是
 * prices[i] - prices[j]。
 * 注意：你必须在开始下一笔交易之前完成当前交易。此外，你不能在已经进行买入或卖出操作的同一天再次进行买入或卖出操作。
 *
 * 通过进行 最多 k 笔交易，返回你可以获得的最大总利润。
 * 示例 1:
 * 输入: prices = [1,7,9,8,2], k = 2
 * 输出: 14
 * 解释:
 * 我们可以通过 2 笔交易获得 14 美元的利润：
 *
 * 一笔普通交易：第 0 天以 1 美元买入，第 2 天以 9 美元卖出。
 * 一笔做空交易：第 3 天以 8 美元卖出，第 4 天以 2 美元买回。
 */
#include <bits/stdc++.h>
using namespace std;
// @lc code=start
class Solution {
  public:
    long long maximumProfit(vector<int>& prices, int k) {
        // int n = prices.size();
        // // 不持有股票也能卖出,wtf
        // vector memo(n, vector<array<long long, 3>>(k + 1, {-1, -1, -1}));
        // // 多一个约束,多一个状态
        // // dfs(i, j, 0/1/2)->持有/未持有/做空
        // auto dfs = [&](this auto&& dfs, int i, int j, int state) {
        //     if (j < 0) {
        //         return LLONG_MIN / 2;
        //         // 交易次数为0, 返回无穷小,这样后面取max取不到, /2防止溢出
        //     }
        //     if (i < 0) {
        //         return state ? LLONG_MIN / 2 : 0;
        //         // 到i < 0时, 第0天持有股票不合法,不该选,不持有返回 0
        //     }
        //     auto& res = memo[i][j][state];
        //     if (res != -1) {
        //         return res;
        //     }
        //     int p = prices[i];
        //     if (state == 0) {
        //         return res = max({dfs(i - 1, j, 0), dfs(i - 1, j, 1) + p,
        //                           dfs(i - 1, j, 2) - p});
        //     }
        //     if (state == 1) {
        //         return res = max(dfs(i - 1, j, 1), dfs(i - 1, j - 1, 0) - p);
        //     }
        //     return res = max(dfs(i - 1, j, 2), dfs(i - 1, j - 1, 0) + p);
        // };
        // return dfs(n - 1, k, 0);

        int n = prices.size();
        // -1 -> k, 一个k+1个状态, 需要k+2个大小的空间
        vector f(n + 1,
                 vector<array<long long, 3>>(
                     k + 2, {LLONG_MIN / 2, LLONG_MIN / 2, LLONG_MIN / 2}));
        // 初始化: i=0:f[0][j][0] = 0
        for (int i = 1; i <= k + 1; i++) {
            f[0][i][0] = 0;
        }
        for (int i = 0; i < n; i++) {
            int p = prices[i];
            for (int j = 1; j <= k + 1; j++) {
                f[i + 1][j][0] =
                    max({f[i][j][0], f[i][j][1] + p, f[i][j][2] - p});
                f[i + 1][j][1] = max(f[i][j][1], f[i][j - 1][0] - p);
                f[i + 1][j][2] = max(f[i][j][2], f[i][j - 1][0] + p);
            }
        }
        return f[n][k + 1][0];
    }
};
```

## 区间 dp

这类题目需要

```cpp
 /* 给你一个字符串 s ，找出其中最长的回文子序列，并返回该序列的长度。
 *
 * 子序列定义为：不改变剩余字符顺序的情况下，删除某些字符或者不删除任何字符形成的一个序列。
 *
 *
 *
 * 示例 1：
 *
 *
 * 输入：s = "bbbab"
 * 输出：4
 * 解释：一个可能的最长回文子序列为 "bbbb" 。
 *
 */
// @lc code=start
class Solution {
  public:
    int longestPalindromeSubseq(string s) {
        int n = s.length();
        vector memo(n, vector<int>(n, -1));
        auto dfs = [&](this auto&& dfs, int i, int j) {
            if (i > j) return 0;
            if (i == j) return 1;
            int& res = memo[i][j];
            if (res != -1) {
                return res;
            }
            if (s[i] == s[j]) {
                return res = dfs(i + 1, j - 1) + 2;
            }
            return res = max(dfs(i + 1, j), dfs(i, j - 1));
        };
        return dfs(0, n - 1);
    }
};

// find the longest palindrome 
class Solution {
  public:
    string longestPalindrome(string s) {
        int n = s.length();
        // vector dp(n, vector(n, 0));
        // int max_i = 0;
        // int maxlen = 1;
        // for (int i = n - 1; i >= 0; i--) {
        //     dp[i][i] = 1;
        //     for (int j = i + 1; j < n; j++) {
        //         dp[i][j] =
        //             (s[i] == s[j]) && (i + 1 > j - 1 || dp[i + 1][j - 1]);
        //         if (dp[i][j] && j - i + 1 > maxlen) {
        //             max_i = i;
        //             maxlen = j - i + 1;
        //         }
        //     }
        // }
        // return s.substr(max_i, maxlen);

        if (n == 0) return "";

        // memo[i][j] 记录 s[i..j] 是否为回文串（1:是，0:否，-1:未计算）
        vector<vector<int>> memo(n, vector<int>(n, -1));
        int maxLen = 1;  // 最长回文长度（至少为1，单个字符）
        int maxI = 0;    // 最长回文的起始索引

        // 记忆化搜索函数：返回 s[i..j] 是否为回文串
        function<int(int, int)> dfs = [&](int i, int j) -> int {
            int& res = memo[i][j];
            // 递归基例：i >= j 时（空串或单个字符）
            if (i >= j) {
                res = 1;  // 单个字符或空串都是回文
                // 单个字符的长度为1，初始maxLen已覆盖，无需更新
                return res;
            }
            // 若已计算过，直接返回结果
            if (res != -1) {
                return res;
            }

            // 递归计算：s[i] == s[j] 时，取决于内部子串 s[i+1..j-1]
            if (s[i] == s[j]) {
                // 内部子串是否为回文
                int inner = dfs(i + 1, j - 1);
                res = inner;  // 内部是回文，则当前也是回文

                // 若当前是回文，检查是否更新最长记录
                if (res == 1) {
                    int currentLen = j - i + 1;
                    if (currentLen > maxLen) {
                        maxLen = currentLen;
                        maxI = i;
                    }
                }
            } else {
                // s[i] != s[j]，当前区间一定不是回文
                res = 0;
            }

            // 无论当前是否为回文，都要检查左右子区间（可能存在更长回文）
            dfs(i + 1, j);  // 检查[i+1..j]
            dfs(i, j - 1);  // 检查[i..j-1]

            return res;
        };

        // 从整个字符串开始递归（会自动分解所有子区间）
        dfs(0, n - 1);

        return s.substr(maxI, maxLen);
    }
};
```

[3472.至多 K 次操作后的最长回文子序列](https://leetcode.cn/problems/longest-palindromic-subsequence-after-at-most-k-operations/description/)

```cpp
 /*
 给你一个字符串 s 和一个整数 k。
 *
 * 在一次操作中，你可以将任意位置的字符替换为字母表中相邻的字符（字母表是循环的，因此 'z' 的下一个字母是 'a'）。例如，将
 * 'a' 替换为下一个字母结果是 'b'，将 'a' 替换为上一个字母结果是 'z'；同样，将
 * 'z' 替换为下一个字母结果是 'a'，替换为上一个字母结果是 'y'。
 *
 * 返回在进行 最多 k 次操作后，s 的 最长回文子序列 的长度。
 *
 * 子序列 是一个 非空 字符串，可以通过删除原字符串中的某些字符（或不删除任何字符）并保持剩余字符的相对顺序得到。
 *
 * 回文 是正着读和反着读都相同的字符串。
 *
 * 示例 1：
 *
 * 输入: s = "abced", k = 2
 *
 * 输出: 3
 *
 * 解释:
 *
 * 将 s[1] 替换为下一个字母，得到 "acced"。
 * 将 s[4] 替换为上一个字母，得到 "accec"。
 *
 * 子序列 "ccc" 形成一个长度为 3 的回文，这是最长的回文子序列。
 *
 */

// @lcpr-template-start
#include <bits/stdc++.h>
using namespace std;
// @lcpr-template-end
// @lc code=start
class Solution {
  public:
    int longestPalindromicSubsequence(string s, int K) {
        // int n = s.size();
        // vector memo(n, vector(n, vector<int>(k + 1, -1)));
        // function<int(int, int, int)> dfs = [&](int i, int j, int k) -> int {
        //     if (i >= j) {
        //         return j - i + 1;  // i=j+1 时返回 0，i=j 时返回 1
        //     }
        //     int& res = memo[i][j][k];  // 注意这里是引用
        //     if (res != -1) {
        //         return res;
        //     }
        //     // three case , not choose i, not choose j, choose i & j
        //     // the case not choose i & j has been included by the front case
        //     res = max(dfs(i + 1, j, k), dfs(i, j - 1, k));  // 不选i或j
        //     int d = abs(s[i] - s[j]);
        //     int op = min(d, 26 - d);
        //     if (op <= k) {
        //         res = max(res, dfs(i + 1, j - 1, k - op) + 2);  // 选i和j
        //     }
        //     return res;
        // };
        // return dfs(0, n - 1, k);

        int n = s.size();
        // 此外还有一个优化：如果 s 可以在 k 次操作内变成回文串，那么直接返回n。

        vector f(K + 1, vector(n, vector<int>(n)));
        // 为了提高访问缓存的效率，把 k
        // 放到第一个维度。这样第一个维度我们只会访问
        // f[k−13],f[k−12],…,f[k]，减少 cache miss。

        for (int k = 0; k <= K; k++) {
            for (int i = n - 1; i >= 0; i--) {
                f[k][i][i] = 1;
                for (int j = i + 1; j < n; j++) {
                    int res = max(f[k][i + 1][j], f[k][i][j - 1]);
                    int d = abs(s[i] - s[j]);
                    int op = min(d, 26 - d);
                    if (op <= k) {
                        res = max(res, f[k - op][i + 1][j - 1] + 2);
                    }
                    f[k][i][j] = res;
                }
            }
        }
        return f[K][0][n - 1];
    }
};
```
