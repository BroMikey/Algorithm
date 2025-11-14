# 双指针题型的思路和解法

相向双指针、同向双指针

本质是双指针都不回溯，只加不减。从而优化时间复杂度。

## 长度最小的子数组

思路是，快指针一直往前移动，当满足sum>target时，即可不向右继续移动fast，移动slow指针向右，为什么不考虑slow指针向右移动一步，fast指针向左也可能满足？因为不可能，即第一次满足后，slow和fast包含的子数组sum就不可能在比该sum大，也就是说，右指针不用往左移动，而只需移动左指针向右。

---

## 水果成篮

在使用滑动窗口时，注意窗口的大小变化是原子的，逐个减小或者逐个增大，并不是

---

## 分组循环

讲解:[2760.最长奇偶子数组-灵神题解](https://leetcode.cn/problems/longest-even-odd-subarray-with-threshold/solutions/2528771/jiao-ni-yi-ci-xing-ba-dai-ma-xie-dui-on-zuspx/)

适用场景：按照题目要求，数组会被分割成若干组，且每一组的判断/处理逻辑是一样的。

核心思想：

```plaintext
    外层循环负责遍历组之前的准备工作（记录开始位置），和遍历组之后的统计工作（更新答案最大值）。
    内层循环负责遍历组，找出这一组最远在哪结束。
```

这个写法的好处是，各个逻辑块分工明确，也不需要特判最后一组（易错点）。以我的经验，这个写法是所有写法中最不容易出 bug 的，推荐大家记住。

时间复杂度乍一看是 O(n2)，但注意变量 i 只会增加，不会重置也不会减少。所以二重循环总共循环 O(n) 次，所以时间复杂度是 O(n)。

==模板==

```python
n = len(nums)
i = 0
while i < n:
    start = i
    while i < n and ...:
        i += 1
    # 从 start 到 i-1 是一组
    # 下一组从 i 开始，无需 i += 1
```

这道题具体代码

```cpp
/*
给你一个下标从 0 开始的整数数组 nums 和一个整数 threshold 。

请你从 nums 的子数组中找出以下标 l 开头、下标 r 结尾 (0 <= l <= r < nums.length) 且满足以下条件的 最长子数组 ：

    nums[l] % 2 == 0
    对于范围 [l, r - 1] 内的所有下标 i ，nums[i] % 2 != nums[i + 1] % 2
    对于范围 [l, r] 内的所有下标 i ，nums[i] <= threshold

以整数形式返回满足题目要求的最长子数组的长度。

注意：子数组 是数组中的一个连续非空元素序列。
*/

class Solution {
public:
    int longestAlternatingSubarray(vector<int> &nums, int threshold) {
        int n = nums.size();
        int ans = 0, i = 0;
        while (i < n) {
            if (nums[i] > threshold || nums[i] % 2) {
                i++; // 直接跳过
                continue;
            }
            int start = i; // 记录这一组的开始位置
            i++; // 开始位置已经满足要求，从下一个位置开始判断
            while (i < n && nums[i] <= threshold && nums[i] % 2 != nums[i - 1] % 2) {
                i++;
            }
            // 从 start 到 i-1 是满足题目要求的（并且无法再延长的）子数组
            ans = max(ans, i - start);
        }
        return ans; 
    }
};
```

==代码重点==:

- 先找**第一个**符合的位置
- 记录开始位置后,记得+1,因为开始位置已经符合,从**下一个位置**开始判断
- 每组中记得加上`i<n`条件
- 退出内部`while`循环后,`i`是该组后第一个不符合的下标,因此`ans`为从`i-1`到`start`的长度,`i-1->start`的长度为 `i-start`

[1957.删除字符使字符串变好](https://leetcode.cn/problems/delete-characters-to-make-fancy-string/description/)

```cpp
/*
一个字符串如果没有 三个连续 相同字符，那么它就是一个 好字符串 。

给你一个字符串 s ，请你从 s 删除 最少 的字符，使它变成一个 好字符串 。

请你返回删除后的字符串。题目数据保证答案总是 唯一的 。
*/
class Solution {
public:
    string makeFancyString(string s) {
        int n = s.length(), i = 0;
        string ans;
        while (i < n) {
            int start = i++;
            while (i < n && s[i] == s[i - 1]) {
                i++;
            }// 一直统计到不相等
            ans += s.substr(start, min(2, i - start));
        }
        return ans;
    }
};
```

---
