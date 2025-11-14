# data_structure

## 枚举技巧

对于 双变量问题，例如两数之和 ai​+aj​=t，可以枚举右边的 aj​，转换成 单变量问题，也就是在 aj​ 左边查找是否有 ai​=t−aj​，这可以用哈希表维护。

我把这个技巧叫做 枚举右，维护左。

### 枚举右,维护左

```cpp
/*
给定一个整数数组 nums 和一个整数目标值 target，请你在该数组中找出 和为目标值 target  的那 两个 整数，并返回它们的数组下标。

你可以假设每种输入只会对应一个答案，并且你不能使用两次相同的元素。

你可以按任意顺序返回答案。
*/
class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        unordered_map<int, int> idx;
        for(int j = 0;j < nums.size(); j ++){
            auto it = idx.find(target - nums[j]);
            if(it != idx.end()){
                return {it->second, j};
            }
            idx[nums[j]] = j;
        }   
        return {-1,-1};
    }
};
```

```cpp
/*
给你一个二维整数数组 points，其中 points[i] = [xi, yi] 表示第 i 个点在笛卡尔平面上的坐标。

水平梯形 是一种凸四边形，具有 至少一对 水平边（即平行于 x 轴的边）。两条直线平行当且仅当它们的斜率相同。

返回可以从 points 中任意选择四个不同点组成的 水平梯形 数量。

由于答案可能非常大，请返回结果对 109 + 7 取余数后的值。
*/
class Solution {
public:
    int countTrapezoids(vector<vector<int>>& points) {
        const int MOD = 1'000'000'007;
        unordered_map<int, int> cnt;
        for (auto& p : points) {
            cnt[p[1]]++; // 统计每一行（水平线）有多少个点
        }

        long long ans = 0, s = 0;
        // s 统计之前所有的
        for (auto& [_, c] : cnt) {
            long long k = 1LL * c * (c - 1) / 2;
            ans += s * k;
            s += k;
        }
        return ans % MOD;
    }
};
```

#### 记得写公式,使用代数求题眼

[3371. 识别数组中的最大异常值](https://leetcode.cn/problems/identify-the-largest-outlier-in-an-array/solutions/3006328/mei-ju-yi-chang-zhi-pythonjavacgo-by-end-wb3g)
设异常值为 x，元素和为 y，那么其余 n−2 个数的和也是 y，所以 x+2y 就是整个 nums 数组的元素和 total，即
x+2y=total

也就是说，问题相当于从 nums 中选出两个（下标不同的）数 x 和 y，满足 x+2y 等于一个定值。你需要计算 x 的最大值是多少。

```cpp
/*
给你一个整数数组 nums。该数组包含 n 个元素，其中 恰好 有 n - 2 个元素是 特殊数字 。剩下的 两个 元素中，一个是所有 特殊数字 的 和 ，另一个是 异常值 。

异常值 的定义是：既不是原始特殊数字之一，也不是所有特殊数字的和。

注意，特殊数字、和 以及 异常值 的下标必须 不同 ，但可以共享 相同 的值。

返回 nums 中可能的 最大异常值。
*/
class Solution {
public:
    int getLargestOutlier(vector<int>& nums) {
        int total = 0;
        unordered_map<int, int> cnt;
        for (auto& x : nums) {
            cnt[x]++;
            total += x;
        }
        // x + 2y = total, x 为异常值, y 为和
        int ans = INT_MIN;
        for (auto x : nums) {
            cnt[x]--;
            if ((total - x) % 2 == 0 && cnt[(total - x) / 2] > 0) {
                ans = max(ans, x);
            }
            cnt[x]++;
        }
        return ans;
    }
};
```

[1031. 两个非重叠子数组的最大和](https://leetcode.cn/problems/maximum-sum-of-two-non-overlapping-subarrays/description/)

this problem can be divided into two phrase, A is the front phase, B is the second phase

so the ans is in two: 1 2 A 0 B 1, 1 B 0 1 A 2(example)

the traversal is changing all the second one and get the max first one.

```cpp
 /* 给你一个整数数组 nums 和两个整数 firstLen 和
 * secondLen，请你找出并返回两个非重叠 子数组 中元素的最大和，长度分别为
 * firstLen 和 secondLen 。
 *
 * 长度为 firstLen 的子数组可以出现在长为 secondLen
 * 的子数组之前或之后，但二者必须是不重叠的。
 *
 * 示例 1：
 *
 * 输入：nums = [0,6,5,2,2,5,1,9,4], firstLen = 1, secondLen = 2
 * 输出：20
 * 解释：子数组的一种选择中，[9] 长度为 1，[6,5] 长度为 2。
 */
class Solution {
public:
    int maxSumTwoNoOverlap(vector<int>& nums, int firstLen, int secondLen) {
        int n = nums.size(), ans = 0;
        vector<int> s(n + 1);
        int maxSumA = 0, maxSumB = 0;
        partial_sum(nums.begin(), nums.end(), s.begin() + 1);
        for (int i = firstLen + secondLen; i <= n; i++) {
            // 1 A B 1 1
            maxSumA = max(maxSumA, s[i - firstLen] - s[i - firstLen - secondLen]);
            maxSumB = max(maxSumB, s[i - secondLen] - s[i - secondLen - firstLen]);
            ans = max(ans, max(maxSumA + s[i] - s[i - firstLen],
                               maxSumB + s[i] - s[i - secondLen]));
        }
        return ans;
    }
};
```

#### 求好数对数目

这道题是一道求数目的经典题, 关键在于i < j这一限制

当我们遇到一个j时, 增加的好数对的数目等于左边满足另一条件的数的个数!

```cpp
/*
给你一个整数数组 nums 。
如果一组数字 (i,j) 满足 nums[i] == nums[j] 且 i < j ，就可以认为这是一组 好数对 。
返回好数对的数目。

输入：nums = [1,2,3,1,1,3]
输出：4
解释：有 4 组好数对，分别是 (0,3), (0,4), (3,4), (2,5) ，下标从 0 开始
*/
class Solution {
public:
    int numIdenticalPairs(vector<int>& nums) {
        int ans = 0;
        unordered_map<int, int> cnt;
        for (int x : nums) { // x = nums[j]
            ans += cnt[x]++;
            // 直接加上左边x的个数
        }
        return ans;
    }
};
```

变形 + 正难则反思想

坏数对数目等于总数目 - 好数对数目

```cpp
/*
给你一个下标从 0 开始的整数数组 nums 。如果 i < j 且 j - i != nums[j] - nums[i] ，那么我们称 (i, j) 是一个 坏数对 。
请你返回 nums 中 坏数对 的总数目。

示例 1：
输入：nums = [4,1,3,3]
输出：5
*/
class Solution {
public:
    long long countBadPairs(vector<int>& nums) {
        // j - i != nums[j] - nums[i]
        // j - nums[j] != i - nums[i]
        // cnt 记录 <j - nums[j], cnt>
        // unordered_map<int, int> cnt;
        // long long ans = 0;
        // auto get = [&](int c){
        //     long long ret = 0;
        //     for(auto& [n, count]:cnt){
        //         if(n != c){
        //             ret += count;
        //         }
        //     }
        //     return ret;
        // };
        // for(int i = 0; i < nums.size(); i++){
        //     ans += get(i-nums[i]);
        //     cnt[i - nums[i]]++;
        // }
        // return ans;

        // 正难则反, 使用总的坏数对的数目减去不是的数目
        int n = nums.size();
        long long ans = 1ll * (n - 1) / 2 * n;
        unordered_map<int, int> cnt;
        for (int i = 0; i < n; i++) {
            ans -= cnt[nums[i] - i]++;// 减去相等的数对数目, 剩下的就是不想等的数对
        }
        return ans;
    }
};
```

### 枚举中间

how to memo the suf?

```cpp
for(auto& x:nums){
    suf[x]++;
}
for(auto& x:nums){
    suf[x]--;
    // so the suf[x] is the count of x from i -> n-1
    // code here
    pre[x]++;
}
```

[3583.统计特殊三元组](https://leetcode.cn/problems/count-special-triplets/description)

```cpp
/* 给你一个整数数组 nums。
 *
 * 特殊三元组 定义为满足以下条件的下标三元组 (i, j, k)：
 *
 * 0 <= i < j < k < n，其中 n = nums.length
 * nums[i] == nums[j] * 2
 * nums[k] == nums[j] * 2
 *
 * 返回数组中 特殊三元组 的总数。

 *
 * 由于答案可能非常大，请返回结果对 10^9 + 7 取余数后的值。
 *
 * 示例 1：
 * 输入： nums = [6,3,6]
 * 输出： 1
 * 解释：
 * 唯一的特殊三元组是 (i, j, k) = (0, 1, 2)，其中：
 * nums[0] = 6, nums[1] = 3, nums[2] = 6
 * nums[0] = nums[1] * 2 = 3 * 2 = 6
 * nums[2] = nums[1] * 2 = 3 * 2 = 6
 *
 */
class Solution {
    const int MOD = 1e9 + 7;

  public:
    /*
      int specialTriplets(vector<int>& nums) {
          // 0 <= i < j < k < n，其中 n = nums.length
          // nums[i] == nums[j] * 2
          // nums[k] == nums[j] * 2
          unordered_map<int, int> suf;
          for (auto x : nums) {
              suf[x]++;
          }
          // 右边的元素出现次数，可以先统计整个数组，然后再次遍历数组，撤销
      [0,j]
          //      中统计的元素出现次数，即为 [j+1,n−1] 中的元素出现次数。
          // 左边的元素出现次数，可以一边遍历 nums，一边统计。
          long long ans = 0;
          unordered_map<int, int> pre;
          for (auto& x : nums) {
              suf[x]--;
              ans += 1ll * pre[2 * x] * suf[2 * x];
              pre[x]++;
          }
          return ans % MOD;
      }*/
    int specialTriplets(vector<int>& nums) {
        // 0 <= i < j < k < n，其中 n = nums.length
        // nums[i] == nums[j] * 2
        // nums[k] == nums[j] * 2
        // memo the count of (i, j) that nums[j] == nums[i]*2
        unordered_map<int, int> cnt1;
        // get every num's count
        unordered_map<int, long long> cnt12;
        long long cnt123 = 0;
        // finally add cnt12[x / 2] to cnt123
        for (auto& x : nums) {
            if (x % 2 == 0) {
                cnt123 += cnt12[x / 2];
            }
            cnt12[x] += cnt1[x * 2];
            cnt1[x]++;
        }
        return cnt123 % MOD;
    }
};
```

 [1930.长度为 3 的不同回文子序列](https://leetcode.cn/problems/unique-length-3-palindromic-subsequences/description/)

```cpp
 /* algorithms
 
 * 给你一个字符串 s ，返回 s 中 长度为 3 的不同回文子序列 的个数。
 *
 * 即便存在多种方法来构建相同的子序列，但相同的子序列只计数一次。
 *
 * 回文 是正着读和反着读一样的字符串。
 *
 * 子序列
 * 是由原字符串删除其中部分字符（也可以不删除）且不改变剩余字符之间相对顺序形成的一个新字符串。
 *
 *
 * 例如，"ace" 是 "abcde" 的一个子序列。

 * 示例 1：
 *
 * 输入：s = "aabca"
 * 输出：3
 * 解释：长度为 3 的 3 个回文子序列分别是：
 * - "aba" ("aabca" 的子序列)
 * - "aaa" ("aabca" 的子序列)
 * - "aca" ("aabca" 的子序列)
 */

// @lcpr-template-start
#include <bits/stdc++.h>
using namespace std;
// @lcpr-template-end
// @lc code=start
class Solution {
  public:
    int countPalindromicSubsequence(string s) {
        int n = s.length();
        int pre[26], suf[26], has[26];
        for (auto& c : s) {
            suf[c - 'a']++;
        }
        int ans = 0;
        for (int i = 0; i < n; i++) {
            auto c = s[i] - 'a';
            suf[c]--;
            for (int j = 0; j < 26; j++) {
                if (pre[j] > 0 && suf[j] > 0) {
                    has[c] |= 1 << j;
                }
            }
            pre[c]++;
        }
        for (auto& h : has) {
            ans += __builtin_popcount(h);
        }
        return ans;
    }
};

```

### 遍历对角线

- 对于每条对角线，行号 i 减列号 j 是一个定值。比如正中间对角线（主对角线）的 i−j 恒为 0。（可以回想一下 51. N 皇后 的写法）
- 副对角线, ij和是定值

```cpp
/*
给你一个大小为 n x n 的整数方阵 grid。返回一个经过如下调整的矩阵：

    左下角三角形（包括中间对角线）的对角线按 非递增顺序 排序。
    右上角三角形 的对角线按 非递减顺序 排序。

*/
class Solution {
public:
    vector<vector<int>> sortMatrix(vector<vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        // 2, 1, 0, -1, -2
        // k = i - j + n
        // 5, 4, 3, 2, 1
        // 1 -> m + n - 1
        // j = i + n - k
        // i = k + j - n
        // 求出最小j,最大j,遍历j时求出对应i 
        for(int k = 1; k < m + n; k++){
            // j > 0, < n, 
            int min_j = max(0, n - k);
            int max_j = min(n - 1, (m-1) + n - k);
            vector<int> a;
            for(int j = min_j; j <= max_j; j++){
                int i = k + j - n;
                a.push_back(grid[i][j]);
            }
            if(min_j > 0){
                ranges::sort(a);
            }else{
                ranges::sort(a, greater<int>());
            }
            //填回
            for(int j = min_j; j <= max_j; j++){
                int i = k + j - n;
                grid[i][j] = a[j - min_j];
            }
        }
        return grid;
    }
};
```

#### 前后缀分解

[前后缀分解题单](https://leetcode.cn/problems/minimum-sum-of-mountain-triplets-ii/solutions/2493548/mei-ju-numsj-qian-hou-zhui-fen-jie-pytho-tskf/)

## 前缀和

[前缀和](https://leetcode.cn/problems/range-sum-query-immutable/solutions/2693498/qian-zhui-he-ji-qi-kuo-zhan-fu-ti-dan-py-vaar/)

扩展出的问题:[扩展](https://leetcode.cn/problems/range-sum-query-immutable/solutions/2693498/qian-zhui-he-ji-qi-kuo-zhan-fu-ti-dan-py-vaar/)

1. 如何计算数组元素到某个数的距离之和？见  2602. 使数组元素全部相等的最少操作次数，
2. 如何计算元素和等于 k 的子数组个数？见  560. 和为 K 的子数组
3. 把 nums 改成二维矩阵，如何计算子矩阵的元素和？见  304. 二维区域和检索 - 矩阵不可变，
4. 如果可以修改 nums 的元素值呢？见  307. 区域和检索 - 数组可修改，
5. 对于  53. 最大子数组和，除了 DP 做法外，还可以用 前缀和 解决。这一做法可以扩展到子数组长度有下限/上限，子数组元素和有上限等。[变形](https://leetcode.cn/problems/maximum-subarray/solutions/2533977/qian-zhui-he-zuo-fa-ben-zhi-shi-mai-mai-abu71/)

### 前缀和基础

一般地，任意子数组都是一个前缀去掉前缀后的结果。所以任意子数组的和，都可以表示为两个前缀和的差。

为方便描述，把 nums 记作 a，设其长度为 n。

对于数组 a，计算它的长为 n+1 的前缀和数组 s，即 a 的前 0 个数的和，前 1 个数的和，前 2 个数的和……前 n 个数的和。

```plaintext
s[0] = 0
s[1] = a[0]
s[2] = a[0] + a[1]
s[i] = a[0] + a[1] + ... + a[i - 1]
s[i + 1] = a[0] + a[1] + ... + a[i]
......
s[n] = a[0] + a[1] + ... + a[n - 1]
```

**问**：为什么要定义 s[0]=0，这样做有什么好处？

**答**：如果 left=0，要计算的子数组是一个前缀（从 a[0] 到 a[right]）。按照公式，我们要用 s[right+1] 减去 s[0]。如果不定义 s[0]=0，就必须特判 left=0 的情况了（读者可以试试）。通过定义 s[0]=0，任意子数组（包括前缀）都可以表示为两个前缀和的差。此外，如果 a 是空数组，定义 s[0]=0 的写法是可以兼容这种情况的。

```cpp
class NumArray {
    vector<int> s;

public:
    NumArray(vector<int>& nums) {
        s.resize(nums.size() + 1);// 大小为 n + 1
        for (int i = 0; i < nums.size(); i++) {
            s[i + 1] = s[i] + nums[i]; // 求前缀和的写法
        }
    }

    int sumRange(int left, int right) {
        // 求[left, right]的和(闭区间)
        // 1 2 3 4 5 6 
        return s[right + 1] - s[left];
        // 这里为什么是 s[right + 1] - s[left]?
        // left right is index 
        // 因为求解闭区间left -> right的和, 所以得到的结果应该是nums数组中[left, right]中的和, 对应到前缀和数组中就是 前right 个数字的和 - 前left - 1 个数字的和
        // 不过s数组的大小为n+1, 含义是前i个数字的和, 使用nums数组下标要 + 1
    }
};
```

==简洁写法==

```cpp
void PrefixSum(vector<int>& nums){
    int n = nums.size();
    vector<int> s(n + 1); // 前缀和
    partial_sum(nums.begin(), nums.end(), s.begin() + 1);  
    // partial_sum函数对nums.begin()到nums.end()的元素执行op操作, 结果存储在s.begin() + 1开始的位置
/*
std::partial_sum(nums.cbegin(), nums.cend(), s.begin(), std::multiplies<int>());
// 上面语句的作用是将nums数组的元素累乘, 结果存储在s数组中
*/
}
```

#### 统计[l,r]奇偶个数

这道题巧妙使用了前缀和的性质：O(1)得到 某一段 性质的和，性质并不是简单的数值，还能是当前元素与前一元素的关系
[3152.特殊数组](https://leetcode.cn/problems/special-array-ii/solutions/2782830/qian-zhui-he-wei-yun-suan-pythonjavacgo-3pvya/)

```cpp
class Solution {
public:
    vector<bool> isArraySpecial(vector<int>& nums, vector<vector<int>>& queries) {
        vector<int> s(nums.size());
        for (int i = 1; i < nums.size(); i++) {
            s[i] = s[i - 1] + (nums[i - 1] % 2 == nums[i] % 2);
        }
        vector<bool> ans(queries.size());
        for (int i = 0; i < queries.size(); i++) {
            auto& q = queries[i];
            ans[i] = s[q[0]] == s[q[1]];
        }
        return ans;
    }
};
```

### 前缀和和哈希表

一个经常使用的定理是同余定理: (b - a) % k = 0; b % k = a % k;

[560.和为k的子数组](https://leetcode.cn/problems/subarray-sum-equals-k/solutions/2781031/qian-zhui-he-ha-xi-biao-cong-liang-ci-bi-4mwr/)

模板题

```cpp
/*
给你一个整数数组 nums 和一个整数 k ，请你统计并返回 该数组中和为 k 的子数组的个数 。

子数组是数组中元素的连续非空序列。
*/
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        unordered_map<int, int> cnt;
        int s = 0, ans = 0;
        cnt[0] = 1;
        for (auto& x : nums) {
            s += x;
            ans += cnt.count(s - k) ? cnt[s - k] : 0;
            cnt[s]++;
        }
        return ans;
    }
};

//2588:统计美丽子数组的数目
/*
class Solution {
public:
    long long beautifulSubarrays(vector<int>& nums) {
        // 求 子数组中 每个为1的位的个数都是偶数的 子数组的个数
        // cnt 统计每一位为1 的个数
        //
        unordered_map<int, int> cnt;
        long long ans = 0;
        int s = 0;
        for (auto x : nums) {
            s ^= x;
            ans += cnt[s]++;
        }
        return ans;
    }
};
*/
```

[523.连续的子数组和](https://leetcode.cn/problems/continuous-subarray-sum/description/)

```cpp
/*
给你一个整数数组 nums 和一个整数 k ，如果 nums 有一个 好的子数组 返回 true ，否则返回 false：

一个 好的子数组 是：

长度 至少为 2 ，且
子数组元素总和为 k 的倍数。
*/
class Solution {
public:
    bool checkSubarraySum(vector<int>& nums, int k) {
        // 长度>=2
        // 和为k的倍数
        int n = nums.size();
        if (n < 2)
            return false;
        unordered_map<int, int> cnt;
        cnt[0] = -1;
        int s = 0;
        for (int i = 0; i < n; i++) {
            s += nums[i];
            int key = s % k;
            if (cnt.count(key)) {
                if (i - cnt[key] >= 2) {
                    return true;
                }
            }else {
                cnt[key] = i;
                // 因为要求是否有好的子数组, 因此只保存距离最远的下标即可, 即在cnt无记录的时候记录下标
            }
        }
        return false;
    }
};
```

做了几道题, 觉得也差不多该摸到一些门道了, 写一道中等还是想不出来

[525.连续数组](https://leetcode.cn/problems/contiguous-array/solutions/809818/dong-tu-yan-shi-qian-zhui-he-si-xiang-by-z2no/)

1. 求一段数组中1数量和0数量相同的子数组->1的数量 - 0的数量= 0
2. nums[i] = 1 视作 +1, nums[i] = 0视作-1->转换为求和为0的子数组
3. 使用前缀和处理元素和, 问题->求前缀和之差等于0->求两个前缀和相同

```cpp
//给定一个二进制数组 nums , 找到含有相同数量的 0 和 1 的最长连续子数组，并返回该子数组的长度。
class Solution {
  public:
    int findMaxLength(vector<int>& nums) {
        // 前缀和中存放前一段中最长的
        int n = nums.size();
        unordered_map<int, int> cnt;
        cnt[0] = -1;
        int cur = 0, ans = 0;
        for (int i = 0; i < n; i++) {
            nums[i] == 0 ? cur-- : cur++;
            if (cnt.count(cur)) {
                ans = max(ans, i - cnt[cur]);
            } else { 
                cnt[cur] = i;
            }
        }
        return ans;
    }
};
```

#### 负数前缀和的处理

[974.和可被 K 整除的子数组](https://leetcode.cn/problems/subarray-sums-divisible-by-k/solutions/2504165/tong-yu-ding-li-yu-wei-shi-yao-dui-yu-sh-9rwx/)

这道题要知道同余定理：(b - a) % k = 0; b % k = a % k;

补充：前缀和 为负数 的情况
 拿K = 4为例，求出某个前缀和为 -1，-1 % K 应该为 3，但有的编程语言 -1 % K = -1 这个 -1，要加上 K，转成正 3。
 为什么 preSum 值为 -1 和 3 需要归为同一类？因为：
 -1 和 3 分别模 4 的结果看似不相等，但前缀和之差：3-(-1) 等于 4。4 % K = 0，即所形成的子数组满足元素和被 4 整除。所以前缀和 -1 和 3 其实是等价的。

```cpp
/*
给定一个整数数组 nums 和一个整数 k ，返回其中元素之和可被 k 整除的非空 子数组 的数目。

子数组 是数组中 连续 的部分。
*/

/*
这道题，知道同余定理就简单了，根据前缀和的定义，要求得的b的个数等于和b%k值相同的一段数组和a%k的个数
*/
class Solution {
public:
    int subarraysDivByK(vector<int>& nums, int k) {
        // 4 5 0 -2 -3 1
        // 统计前面前缀和中有 s%k 的个数， and x%k 的个数
        vector<int> cnt(k,0);
        // unordered_map<int, int> cnt;
        cnt[0]++;
        int ans = 0,s = 0;
        for(auto& x:nums){
            s += x;
            int key = (s % k + k) % k;
            // 这里要将负数前缀转换为正的
            printf("%d\n",key);
            ans += cnt[key]++;
        }
        return ans;
    }
};
```

### 距离之和

[2602. 使数组元素全部相等的最少操作次数](https://leetcode.cn/problems/minimum-operations-to-make-all-array-elements-equal/solutions/2191417/yi-tu-miao-dong-pai-xu-qian-zhui-he-er-f-nf55/)

这道题是将所有元素修改为q, 因此查找排序后查找 >= q的第一个位置, 之后
![alt text](https://pic.leetcode.cn/1679808210-FVsAou-t3.png)
按照这张图求出蓝色和绿色面积即可

```cpp
 /* 给你一个正整数数组 nums 。
 * 同时给你一个长度为 m 的整数数组 queries 。第 i 个查询中，你需要将 nums 中所有元素变成 queries[i] 。你可以执行以下操作
 * 任意 次：
 * 
 * 将数组里一个元素 增大 或者 减小 1 。
 * 
 * 请你返回一个长度为 m 的数组 answer ，其中 answer[i]是将 nums 中所有元素变成 queries[i] 的 最少 操作次数。
 */
class Solution {
public:
    vector<long long> minOperations(vector<int>& nums, vector<int>& queries) {
        // 求出q中每一个元素中nums[i]与所有其他元素的距离
        ranges::sort(nums);
        int n = nums.size();525
        vector<long long> preSum(n + 1);
        for (int i = 0; i < n; i++) {
            preSum[i + 1] = preSum[i] + nums[i];
        }
        int m = queries.size();
        vector<long long> ans(m);
        for (int i = 0; i < m; i++) {
            int q = queries[i];
            long long j = lower_bound(nums.begin(), nums.end(), q) - nums.begin();
            long long left = 1ll*q * j - preSum[j];
            long long right = 1ll*preSum[n] - preSum[j] - q * (n - j);
            // 这里perSum[n] - perSum[j] 而不是j - 1, 具体查看图片
            ans[i] = left+right;
        }
        return ans;
    }
};
```

[2615.等值距离和](https://leetcode.cn/problems/sum-of-distances/solutions/2216380/zhao-ban-2602-ti-by-endlesscheng-6pbi/)

```cpp
/*
给你一个下标从 0 开始的整数数组 nums 。现有一个长度等于 nums.length 的数组 arr 。对于满足 nums[j] == nums[i] 且 j != i 的所有 j ，arr[i] 等于所有 |i - j| 之和。如果不存在这样的 j ，则令 arr[i] 等于 0 。

返回数组 arr 。
*/
class Solution {
  public:
    vector<long long> distance(vector<int>& nums) {
        // 查找 某一元素 与 特定元素 的距离和
        int n = nums.size();
        unordered_map<int, vector<int>> cnt;
        for (int i = 0; i < n; i++) {
            cnt[nums[i]].push_back(i);
        }

        vector<long long> ans(n);
        long long s[n + 1];
        s[0] = 0;
        for (auto& [_, a] : cnt) {
            int m = a.size();
            for (int i = 0; i < m; i++) {
                s[i+1] = s[i] + a[i];
            }
            for (int i = 0; i < m; i++) {
                long long target = a[i];
                long long left = target * i - s[i];
                long long right = s[m] - s[i] - (m - i) * target;
                ans[target] = left + right;
            }
        }
        return ans;
    }
};
```

[2968.执行操作使频率分最大](https://leetcode.cn/problems/apply-operations-to-maximize-frequency-score/description/)

中位数贪心: 定理：将 a 的所有元素变为 a 的中位数是最优的。

```cpp
/*
给你一个下标从 0 开始的整数数组 nums 和一个整数 k 。

你可以对数组执行 至多 k 次操作：

    从数组中选择一个下标 i ，将 nums[i] 增加 或者 减少 1 。

最终数组的频率分数定义为数组中众数的 频率 。

请你返回你可以得到的 最大 频率分数。

众数指的是数组中出现次数最多的数。一个元素的频率指的是数组中这个元素的出现次数。
*/

class Solution {
public:
    int maxFrequencyScore(vector<int>& nums, long long k) {
        ranges::sort(nums);
        int n = nums.size();
        vector<long long> s(n + 1, 0);
        for (int i = 0; i < n; i++) {
            s[i + 1] = s[i] + nums[i];
        }

        auto distance = [&](int l, int i, int r) -> long long {
            long long left = (long long)nums[i] * (i - l) - (s[i] - s[l]);
            long long right =
                s[r + 1] - s[i + 1] - (long long)nums[i] * (r - i);
            return left + right;
        };
        int ans = 0;
        for (int l = 0, i = 0; i < n; i++) {
            while (distance(l, (l + i) / 2, i) > k) {
                l++;
            }
            ans = max(ans, i - l + 1);
        }
        return ans;
    }
};
```

### 前缀异或和

### 二维前缀和

![alt text](https://pic.leetcode.cn/1692152740-dSPisw-matrix-sum.png)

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

## 差分

什么时候使用差分? 需要对数组的一段数据同时进行修改时

考虑数组 a=[1,3,3,5,8]，对其中的相邻元素两两作差（右边减左边），得到数组 [2,0,2,3]。然后在开头补上 a[0]，得到差分数组
d=[1,2,0,2,3]

这有什么用呢？如果从左到右累加 d 中的元素，我们就「还原」回了 a 数组 [1,3,3,5,8]。这类似求导与积分。

这又有什么用呢？现在把连续子数组 a[1],a[2],a[3] 都加上 10，得到 a′=[1,13,13,15,8]。再次两两作差，并在开头补上 a′[0]，得到差分数组
d′=[1,12,0,2,−7]

对比 d 和 d′，可以发现只有 d[1] 和 d[4] 变化了，这意味着对 a 中连续子数组的操作，可以转变成对差分数组 d 中两个数的操作。
定义和性质

对于数组 a，定义其差分数组（difference array）为

d[i]=

- a[0], i=0
- a[i]−a[i−1], i≥1​

性质 1：从左到右累加 d 中的元素，可以得到数组 a。

性质 2：如下两个操作是等价的。

- 把 a 的子数组 a[i],a[i+1],…,a[j] 都加上 x。
- 把 d[i] 增加 x，把 d[j+1] 减少 x。

利用性质 2，我们只需要 **O(1) 的时间**就可以完成对 a 的子数组的操作。最后利用性质 1 从差分数组复原出数组 a。

注：也可以这样理解，d[i] 表示把下标 ≥i 的数都加上 d[i]。

### 一维差分

[1094.拼车](https://leetcode.cn/problems/car-pooling/description/)

```cpp
/*
车上最初有 capacity 个空座位。车 只能 向一个方向行驶（也就是说，不允许掉头或改变方向）

给定整数 capacity 和一个数组 trips ,  trips[i] = [numPassengersi, fromi, toi] 表示第 i 次旅行有 numPassengersi 乘客，接他们和放他们的位置分别是 fromi 和 toi 。这些位置是从汽车的初始位置向东的公里数。

当且仅当你可以在所有给定的行程中接送所有乘客时，返回 true，否则请返回 false。
*/
class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        int d[1001]{};
        for(auto &t:trips){
            auto num = t[0], from = t[1], to = t[2];
            d[from]+=num;
            d[to-1 + 1]-=num;
        }

        int s = 0;
        for(int v:d){
            s+=v;
            if(s > capacity){
                return false;
            }
        }
        return true;
    }
};
```

### 二维差分

![二维差分](https://pic.leetcode.cn/1702439895-HZofag-LC2132-c.png)

```cpp
/*
给你一个 m x n 的二进制矩阵 grid ，每个格子要么为 0 （空）要么为 1 （被占据）。

给你邮票的尺寸为 stampHeight x stampWidth 。我们想将邮票贴进二进制矩阵中，且满足以下 限制 和 要求 ：

    覆盖所有 空 格子。
    不覆盖任何 被占据 的格子。
    我们可以放入任意数目的邮票。
    邮票可以相互有 重叠 部分。
    邮票不允许 旋转 。
    邮票必须完全在矩阵 内 。

如果在满足上述要求的前提下，可以放入邮票，请返回 true ，否则返回 false 。
*/
class Solution {
public:
    bool possibleToStamp(vector<vector<int>>& grid, int stampHeight,
                         int stampWidth) {
        int m = grid.size(), n = grid[0].size();
        vector s(m + 1, vector<int>(n + 1, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                s[i + 1][j + 1] =
                    s[i][j + 1] + s[i + 1][j] - s[i][j] + grid[i][j];
            }
        }

        vector d(m + 2, vector<int>(n + 2, 0));

        for (int i1 = 1; i1 <= m - stampHeight + 1; i1++) {
            for (int j1 = 1; j1 <= n - stampWidth + 1; j1++) {
                int i2 = i1 + stampHeight - 1;
                int j2 = j1 + stampWidth - 1;
                if (s[i2][j2] - s[i2][j1 - 1] - s[i1 - 1][j2] +
                        s[i1 - 1][j1 - 1] ==
                    0) {
                    // 将这段区域差分数组-1
                    d[i1][j1]++;
                    d[i2 + 1][j1]--;
                    d[i1][j2 + 1]--;
                    d[i2 + 1][j2 + 1]++;
                }
            }
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                d[i + 1][j + 1] += d[i][j + 1] + d[i + 1][j] - d[i][j];
                if (grid[i][j] == 0 && d[i + 1][j + 1] == 0) {
                    return false;
                }
            }
        }
        return true;
    }
};
```

## 栈

可以使用`vector<int>`代替栈，注意使用`vector`代替时，只可使用`push_back(),pop_back()`两个函数，以免出错

同时，栈也可以开数组`stack<int> stacks[26]`;

==最小栈==

使用一个栈存放键值对`pair<int, int`>，`first`存放入栈值，`second`存放前缀最小值

### 求解表达式

求解所有表达式

```cpp


```

```cpp
class Solution {
public:
    int clumsy(int n) {
        stack<int> st;
        st.push(n);
        n--;
        int index = 0;
        while (n > 0) {
            if (index % 4 == 0) {
                st.top() *= n;
            } else if (index % 4 == 1) {
                st.top() /= n;
            } else if (index % 4 == 2) {
                st.push(n);
            } else {
                st.push(-n);
            }
            index++;
            n--;
        }
        int ans = 0;
        while (!st.empty()) {
            ans += st.top();
            st.pop();
        }
        return ans;
    }
};
```

### 单调栈

```cpp
pair<vector<int>, vector<int>> nearestGreater(vector<int>& nums) {
    int n = nums.size();
    // left[i] 是 nums[i] 左侧最近的严格大于 nums[i] 的数的下标，若不存在则为 -1
    vector<int> left(n);
    vector<int> st{-1}; // 哨兵
    for (int i = 0; i < n; i++) {
        int x = nums[i];
        while (st.size() > 1 && nums[st.back()] <= x) { // 如果求严格小于，改成 >=
            st.pop_back();
        }
        left[i] = st.back();
        st.push_back(i);
    }

    // right[i] 是 nums[i] 右侧最近的严格大于 nums[i] 的数的下标，若不存在则为 n
    vector<int> right(n);
    st = {n}; // 哨兵
    for (int i = n - 1; i >= 0; i--) {
        int x = nums[i];
        while (st.size() > 1 && nums[st.back()] <= x) {
            st.pop_back();
        }
        right[i] = st.back();
        st.push_back(i);
    }

    return {left, right};
}
```

## 堆

堆的创建和使用, 两种方式

- heap

    ```cpp
    #include <iostream>
    #include <vector>
    #include <algorithm> // 堆算法所在头文件
    #include <functional> // 用于greater<>

    int main() {
        std::vector<int> v = {3, 1, 4, 1, 5, 9};

        // 1. 创建最大堆（默认）
        std::make_heap(v.begin(), v.end());
        std::cout << "最大堆顶元素: " << v[0] << "\n"; // 输出9

        // 2. 插入元素：先添加到容器末尾，再调用push_heap
        v.push_back(6);// !!!一定先push_back
        std::push_heap(v.begin(), v.end()); // 调整堆结构
        std::cout << "插入6后堆顶: " << v[0] << "\n"; // 仍为9

        // 3. 移除堆顶元素：先调用pop_heap（移至末尾），再删除末尾
        std::pop_heap(v.begin(), v.end()); // 堆顶9移至末尾
        v.pop_back(); // 删除末尾的9
        std::cout << "移除9后堆顶: " << v[0] << "\n"; // 输出6

        // 4. 创建最小堆（需用greater<>）
        std::make_heap(v.begin(), v.end(), std::greater<int>());
        std::cout << "最小堆顶元素: " << v[0] << "\n"; // 输出1

        return 0;
    }
    ```

- priority_queue

    ```cpp
    #include <iostream>
    # include <queue> // priority_queue所在头文件
    # include <vector>
    # include <functional>

    int main() {
        // 1. 最大堆（默认）
        std::priority_queue<int> max_heap;
        max_heap.push(3);
        max_heap.push(1)j;
        max_heap.push(4);
        std::cout << "最大堆顶: " << max_heap.top() << "\n"; // 输出4

        max_heap.pop(); // 移除4
        std::cout << "移除后堆顶: " << max_heap.top() << "\n"; // 输出3

        // 2. 最小堆（需指定Compare为greater<int>）
        // 注意第二个参数要指定容器,一般是vector, 第三个参数才是cmp函数
        std::priority_queue<int, std::vector<int>, std::greater<int>> min_heap;
        min_heap.push(3);
        min_heap.push(1);
        min_heap.push(4);
        std::cout << "最小堆顶: " << min_heap.top() << "\n"; // 输出1

        // 3. 自定义类型（如结构体）
        struct Person {
            int age;
            Person(int a) : age(a) {}
        };
        // 自定义比较：按年龄从小到大（最小堆）
        auto cmp = [](const Person& a, const Person& b) {
            return a.age > b.age; // 注意：priority_queue的比较是"反逻辑"
        };
        std::priority_queue<Person, std::vector<Person>, decltype(cmp)> pq(cmp);
        pq.push(Person(20));
        pq.push(Person(10));
        pq.push(Person(30));
        std::cout << "自定义堆顶年龄: " << pq.top().age << "\n"; // 输出10

        return 0;
    }
    ```

## 字典树

```cpp
struct Node {
    Node* son[26]{};
    bool end = false;
};

class Trie {
    Node* root = new Node();
public:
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

    ~Trie() {
        destroy(root);
    }

    
};
```

## 并查集

并查集是为了快速合并连通分量以及找到元素所属的连通分量, 不过并查集易于合并, 不易于删除, 对于需要删除边的题目, 考虑暴力dfs, 或者逆向思维, 反向加边

例如[]()这道题, 按照时间删除边, 直到连通分量 >= k , 那么我们就可以按照时间从大到小加边, 当连通分量< k的边时返回

以下是灵神完整模板, 不过我们一般不用这么长的, 核心部分就只有fa数组,初始化,find,merge这四个部分
```cpp
// 模板来源 https://leetcode.cn/circle/discuss/mOr1u6/
class UnionFind {
    vector<int> fa; // 代表元
    vector<int> sz; // 集合大小

public:
    int cc; // 连通块个数

    UnionFind(int n) : fa(n), sz(n, 1), cc(n) {
        // 一开始有 n 个集合 {0}, {1}, ..., {n-1}
        // 集合 i 的代表元是自己，大小为 1
        ranges::iota(fa, 0); // iota(fa.begin(), fa.end(), 0);
    }

    // 返回 x 所在集合的代表元
    // 同时做路径压缩，也就是把 x 所在集合中的所有元素的 fa 都改成代表元
    int find(int x) {
        // 如果 fa[x] == x，则表示 x 是代表元
        if (fa[x] != x) {
            fa[x] = find(fa[x]); // fa 改成代表元
        }
        return fa[x];
    }

    // 判断 x 和 y 是否在同一个集合
    bool is_same(int x, int y) {
        // 如果 x 的代表元和 y 的代表元相同，那么 x 和 y 就在同一个集合
        // 这就是代表元的作用：用来快速判断两个元素是否在同一个集合
        return find(x) == find(y);
    }

    // 把 from 所在集合合并到 to 所在集合中
    // 返回是否合并成功
    bool merge(int from, int to) {
        int x = find(from), y = find(to);
        if (x == y) { // from 和 to 在同一个集合，不做合并
            return false;
        }
        fa[x] = y; // 合并集合。修改后就可以认为 from 和 to 在同一个集合了
        sz[y] += sz[x]; // 更新集合大小（注意集合大小保存在代表元上）
        // 无需更新 sz[x]，因为我们不用 sz[x] 而是用 sz[find(x)] 获取集合大小，但 find(x) == y，我们不会再访问 sz[x]
        cc--; // 成功合并，连通块个数减一
        return true;
    }

    // 返回 x 所在集合的大小
    int get_size(int x) {
        return sz[find(x)]; // 集合大小保存在代表元上
    }
};
```
==精简版==

```cpp
class UnionFind{
    vector<int> fa;
public:
    int cc;
    UnionFind(int n):fa(n),cc(n){
        ranges::iota(fa,0);
    }
    
    int find(int x){
        if(fa[x] != x){
            fa[x] = find(fa[x]);// 往上找的同时减小树的深度
        }
        return fa[x];// 返回代表元
    }

    bool merge(int from, int to){
        int x = find(from), y = find(to);
        if(x == y){
            return false;/// 在同一集合
        }
        fa[x] = y;
        cc--;
        return true;
    }
}
```


## 树状数组

为了快速得到数组的某一段的和, 并且还对数组有修改的需求时使用

注意树状数组大小是数组大小+1, 这么写的原因是树状数组的下标从1开始,同时使用add或者pre函数注意传入下标是否需要+1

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
        // 闭区间
        return prefixSum(right + 1) - prefixSum(left);
    }
};
```
==精简版==

```cpp
class Fenwick {
    vector<int> tree;
    inline int low_bit(int i){
        return i & -i;
    }
public:
    Fenwick(int n) : tree(n) {}

    // 把下标为 i 的元素增加 1
    void add(int i) {
        while (i < tree.size()) {
            tree[i]++;
            i += low_bit(i);// 等效于 i += i & -i;
        }
    }

    // 返回下标在 [1,i] 的元素之和
    int pre(int i) {
        int res = 0;
        while (i > 0) {
            res += tree[i];
            i -= low_bit(i);// 等效于 i &= i - 1;
}
        return res;
    }
};
```

使用树状数组时, 经常要用到离散化
```cpp
// 离散化
vector<int> sorted = rating;
sort(sorted.begin(), sorted.end());
sorted.erase(unique(sorted.begin(), sorted.end()), sorted.end());

auto getIdx = [&](int x) {
    return lower_bound(sorted.begin(), sorted.end(), x) - sorted.begin() + 1; // 1-based
};
```

用来统计大于某一数字的个数或者小于某一数字的个数

离散化后, 注意我们处理数组是处理原数组, 然后将数组映射到一个范围中

当我们遍历数组, 将数组所有元素根据离散化后的下标存入树状数组中, 我们求得的pre就是 小于sorted[i]的元素个数!!!

## 线段树

无区间更新
把任意区间用 O(logn) 个区间表示，线段树的每个节点记录对应区间的信息。
- 询问：把询问区间拆分成 O(logn) 个区间，对应着线段树的 O(logn) 个节点，把这 O(logn) 个节点的信息合并，即为答案。
- 单点更新：有 O(logn) 个区间包含被修改的位置，需要更新 O(logn) 个节点的信息。
```cpp
// 依旧灵神模板
// 模板来源 https://leetcode.cn/circle/discuss/mOr1u6/

// 线段树有两个下标，一个是线段树节点的下标，另一个是线段树维护的区间的下标

// 节点的下标：从 1 开始，如果你想改成从 0 开始，需要把左右儿子下标分别改成 node*2+1 和 node*2+2

// 区间的下标：从 0 开始

template<typename T>

class SegmentTree {

    // 注：也可以去掉 template<typename T>，改在这里定义 T
    // using T = pair<int, int>;

    int n;
    vector<T> tree;

    // 合并两个 val
    T merge_val(T a, T b) const {
        return max(a, b); // **根据题目修改**
    }

    // 合并左右儿子的 val 到当前节点的 val
    void maintain(int node) {
        tree[node] = merge_val(tree[node * 2], tree[node * 2 + 1]);
    }

    // 用 a 初始化线段树
    // 时间复杂度 O(n)
    void build(const vector<T>& a, int node, int l, int r) {
        if (l == r) { // 叶子
            tree[node] = a[l]; // 初始化叶节点的值
            return;
        }
        int m = (l + r) / 2;
        build(a, node * 2, l, m); // 初始化左子树
        build(a, node * 2 + 1, m + 1, r); // 初始化右子树
        maintain(node);
    }

    void update(int node, int l, int r, int i, T val) {
        if (l == r) { // 叶子（到达目标）
            // 如果想直接替换的话，可以写 tree[node] = val
            tree[node] = merge_val(tree[node], val);
            return;
        }
        int m = (l + r) / 2;
        if (i <= m) { // i 在左子树
            update(node * 2, l, m, i, val);
        } else { // i 在右子树
            update(node * 2 + 1, m + 1, r, i, val);
        }
        maintain(node);
    }

    T query(int node, int l, int r, int ql, int qr) const {
        if (ql <= l && r <= qr) { // 当前子树完全在 [ql, qr] 内
            return tree[node];
        }
        int m = (l + r) / 2;
        if (qr <= m) { // [ql, qr] 在左子树
            return query(node * 2, l, m, ql, qr);
        }
        if (ql > m) { // [ql, qr] 在右子树
            return query(node * 2 + 1, m + 1, r, ql, qr);
        }
        T l_res = query(node * 2, l, m, ql, qr);
        T r_res = query(node * 2 + 1, m + 1, r, ql, qr);
        return merge_val(l_res, r_res);
    }

public:
    // 线段树维护一个长为 n 的数组（下标从 0 到 n-1），元素初始值为 init_val
    SegmentTree(int n, T init_val) : SegmentTree(vector<T>(n, init_val)) {}

    // 线段树维护数组 a
    SegmentTree(const vector<T>& a) : n(a.size()), tree(2 << bit_width(a.size() - 1)) {
        build(a, 1, 0, n - 1);
    }

    // 更新 a[i] 为 merge_val(a[i], val)
    // 时间复杂度 O(log n)
    void update(int i, T val) {
        update(1, 0, n - 1, i, val);
    }

    // 返回用 merge_val 合并所有 a[i] 的计算结果，其中 i 在闭区间 [ql, qr] 中
    // 时间复杂度 O(log n)
    T query(int ql, int qr) const {
        return query(1, 0, n - 1, ql, qr);
    }

    // 获取 a[i] 的值
    // 时间复杂度 O(log n)
    T get(int i) const {
        return query(1, 0, n - 1, i, i);
    }
};

int main() {
    SegmentTree t(8, 0LL); // 如果这里写 0LL，那么 SegmentTree 存储的就是 long long 数据
    t.update(0, 1LL << 60);
    cout << t.query(0, 7) << endl;

    vector<int> nums = {3, 1, 4, 1, 5, 9, 2, 6};
    // 注意：如果要让 SegmentTree 存储 long long 数据，需要传入 vector<long long>
    SegmentTree t2(nums); // 这里 SegmentTree 存储的是 int 数据
    cout << t2.query(0, 7) << endl;
    return 0;
}
```