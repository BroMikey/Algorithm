# math or derive

[2145. 统计隐藏数组数目](https://leetcode.cn/problems/count-the-hidden-sequences/)
数学推导 的入门示例
[0x3f题解](https://leetcode.cn/problems/count-the-hidden-sequences/solutions/1226681/huan-yuan-chai-fen-shu-zu-by-endlesschen-v38b)

## 公式变形

在有公式的题目，要考虑能否通过变形来简化或形象化需求

## 公式推导

### `min & max`转换

`max{lower - S} = lower - min(S)`、`min{upper - S} = upper - max(S)`诸如此类的推导，简化求解。

## 数组和边界

对于一个数组，其长度有时含义丰富，例如，长度等于个数，同时注意区间的闭合，可以考虑两边界相同时是否还有元素来决定是否+1。

## 前缀和

[0x3f解释](https://leetcode.cn/problems/range-sum-query-immutable/solutions/2693498/qian-zhui-he-ji-qi-kuo-zhan-fu-ti-dan-py-vaar)
presum[0] = 0
presum[1] = nums[0]
presum[2] = nums[0] + nums[1]
presum[3] = nums[0] + nums[1] + nums[2]
...
presum[n] = nums[0] + nums[1] + ... + nums[n-1]
presum.size() = n + 1, n.size() = n

## 差分

对差分数组求前缀和即可还原数组
对于一个数组a=[a1​,...,an​]，他的差分数组为diff=[a1​,a2​−a1​,...,an​−an−1​]对其求前缀和就能还原出a。

## 统计

统计一个范围内的某一元素中的个数`count(q.begin(), q.end(), q[0]);`  

## 距离

等于下标的差
循环数组的距离:`{1,3,1,4,1,3,2}`循环数组,数组中1的下标为`{0,2,4}`,`index(0)`与`index(4)`距离为`4 - n = -3`, `index(4)`到`index(0)`距离为`0 + n = 7`,即认为下标为`-3`和`7`的位置也有一个`1`

## 最大前缀

2070
统计满足某一条件中的有序区间中,最大的一个值,比如每个数组是一个{[1,2],[2,5],[2,3],[3,4],[4,5]}中满足第一个<=2,第二个值最大的是多少?
我们可以将每一个的对的第二个值改为当前及其所有前面的最大的值{[1,2],[2,5],[2,5],[3,5],[4,5]},只需要二分查找>=2+1的位置,然后-1就可以了.

## 子串|子数组的数量

比如长度为k的数组中长度为m的子数组一共有k-m+1个
这样可以减少逐个遍历的情况

## 取模运算

## 循环数组 数学证明解法

[K 次串联后最大子数组之和](https://leetcode.cn/problems/k-concatenation-maximum-sum/solutions/3675237/fu-yong-53-ti-dai-ma-jian-ji-xie-fa-pyth-qmtp/)

```plaintext
给定一个整数数组 arr 和一个整数 k ，通过重复 k 次来修改数组。

例如，如果 arr = [1, 2] ， k = 3 ，那么修改后的数组将是 [1, 2, 1, 2, 1, 2] 。

返回修改后的数组中的最大的子数组之和。注意，子数组长度可以是 0，在这种情况下它的总和也是 0。

由于 结果可能会很大，需要返回的 109 + 7 的 模 。
```

对于这道题,我一上手便想到取模模拟的写法,因为写过类似的题,因此成为了思想钢印.

这道题存在数学解法,参见链接内容,十分巧妙

**定理**：设 s 是 arr 的元素和。如果 s>0，那么 arr+arr 的最大子数组和必然横跨两个 arr，不会在其中一个 arr 中间。


## 置换环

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