# 位运算

利用位运算「并行计算」的特点，我们可以高效地做一些和集合有关的运算。按照常见的应用场景，可以分为以下四类：

- 集合与集合

- 集合与元素

| 术语                 | 集合表示                          | 位运算表示               | 集合示例                                  | 位运算示例                          |
|----------------------|-----------------------------------|--------------------------|-------------------------------------------|-----------------------------------|
| 空集                 | ∅                                 | 0                        |                                            |                                    |
| 单元素集合           | {i}                               | 1 << i                   | {2}                                       | 1 << 2                            |
| 全集                 | U={0,1,2,…,n−1}                   | (1 << n)−1               | {0,1,2,3}                                 | (1 << 4)−1                       |
| 补集                 | ∁U​S=U∖S                          | ((1 << n)−1)⊕s           | U={0,1,2,3}；∁U​{1,2}={0,3}               | ⊕ = 111101101001                  |
| 属于                 | i∈S                              | (s >> i) & 1=1           | 2∈{0,2,3}                                 | (1101 >> 2) & 1=1                 |
| 不属于               | i∉S                              | (s >> i) & 1=0           | 1∉{0,2,3}                                 | (1101 >> 1) & 1=0                 |
| 添加元素             | S∪{i}                            | s ∣ (1 << i)             | {0,3}∪{2}                                 | 1001 ∣ (1 << 2)                   |
| 删除元素             | S∖{i}                            | s&∼(1 << i)              | {0,2,3}∖{2}                               | 1101&∼(1 << 2)                    |
| 删除元素（一定在集合中） | S∖{i}, i∈S                       | s⊕(1 << i)               | {0,2,3}∖{2}                               | 1101⊕(1 << 2)                     |
| 删除最小元素         |                                   | s&(s−1)                  |                                            | 见下                              |

- 遍历集合
- 枚举集合

内置函数， 以__builtin 开头的

1. __builtin_ctz() / __builtin_ctzll() : count trailing zeros,求末尾0个数
2. __builtin_clz() / __builtin_clzll() : count leading zeros求前导0个数
3. __builtin_popcount() : population count引申为求1个数
4. __builtin_ffs() : find first set查找第一个置位(为1的位置, 如8返回4)
6. __builtin_sqrt() / __builtin_sqrtf() / __builtin_sqrtl() : 求解平方根

## 异或的和

### 0->n的异或和

1486
```cpp
int xor_n(int n) {
    switch (n % 4) {
        case 0: return n;
        case 1: return 1;
        case 2: return n + 1;
        default: return 0;
    }
}

```

### 子集的异或和
[1863.运用位运算求解](https://leetcode.cn/problems/sum-of-all-subset-xor-totals/solutions/3614974/on-shu-xue-zuo-fa-pythonjavaccgojsrust-b-9txy/)

重要结论:在有至少一个 1 的情况下，nums(其中只有0,1) 的所有子集的异或和的总和为$2^n−1$,`n=nums.size()`

结论推广:`nums=[3,2,8]`，第 0,1,3 个比特位上有 1，每个比特位对应的「所有子集的异或和的总和」分别为
$2^0⋅2^{n−1}, 2^1⋅2^{n−1}, 2^3⋅2^{n−1}$

相加得
$(2^0+2^1+2^3)⋅2^{n-1}$

### 求解缺失/多余的数字

1. 其余元素出现两次, 找出现一次的两个数

> 260:给你一个整数数组 nums，其中恰好有两个元素只出现一次，其余所有元素均出现两次。 找出只出现一次的那两个元素。给你一个整数数组 nums，其中恰好有两个元素只出现一次，其余所有元素均出现两次。 找出只出现一次的那两个元素。

![找出现一次的两个数](https://pic.leetcode.cn/1697089221-bDdgkc-lc260-c.png)

除了图片中的写法, 第二种方式是计算异或和的尾零的个数，这样可以直接取到 nums[i] 在该比特位上的值，从而避免 if-else。

```cpp
class Solution {
public:
    vector<int> singleNumber(vector<int>& nums) {
        int xor_all = 0;
        for (int x : nums) {
            xor_all ^= x;
        }
        int trailing_zeros = countr_zero((uint32_t) xor_all);

        vector<int> ans(2);
        for (int x : nums) {
            ans[x >> trailing_zeros & 1] ^= x;
        }
        return ans;
    }
};
```

2. 其余元素出现一次, 找出现两次的数字以及缺失数字

> 2965:给你一个下标从 0 开始的二维整数矩阵 grid，大小为 n * n ，其中的值在 [1, n2] 范围内。除了 a 出现 两次，b 缺失 之外，每个整数都 恰好出现一次 。\
> 任务是找出重复的数字a 和缺失的数字 b 。

对于这道题,将数组中再添加1->n*n, 那么a出现3次(出现3次和出现1次是一样的), b出现一次, 其余元素出现两次, 就转换为了1的情况

3. 其余元素出现一次, 找出现两次的数字

> 3289:存在一个数字列表 nums，其中包含从 0 到 n - 1 的整数。每个数字本应 只出现一次，然而，有 两个 顽皮的数字额外多出现了一次，使得列表变得比正常情况下更长。\
> 为了恢复 Digitville 的和平，作为小镇中的名侦探，请你找出这两个顽皮的数字。

这道题, 跟2一样, 将数组中添加0->n-1这n个数, 那么顽皮数字出现次数为3, 其他数字为2, 遍历两次后跟1一样


## 枚举子集

[2397.被列覆盖的最多行数](https://leetcode.cn/problems/maximum-rows-covered-by-columns/solutions/1798794/by-endlesscheng-dvxe/)

```cpp
class Solution {
  public:
    int maximumRows(vector<vector<int>>& matrix, int numSelect) {
        int ans = 0;
        int m = matrix.size();     // 行数
        int n = matrix[0].size();  // 列数
        int subsets = 0;
        vector<int> mask(m, 0);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                mask[i] |= (matrix[i][j] << j);
            }
        }
        for (int subset = 0; subset < (1 << n); subset++) {
            
            if (__builtin_popcount(subset) == numSelect) {
                int cover_rows = 0;
                for (int i = 0; i < m; i++) {
                    if ((subset & mask[i]) == mask[i]) cover_rows++;
                }
                ans = max(ans, cover_rows);
            }
        }
        return ans;
    }
};
```

```cpp
// 求子集很方便
class Solution {
  public:
    bool checkEqualPartitions(vector<int>& nums, long long target) {
        int n = nums.size();
        int u = (1 << n) - 1;
        for (int s = 0; s < u; s++) {  // 遍历所有子集
            long long mul1 = 1, mul2 = 1;
            for (int i = 0; i < n && mul1 <= target && mul2 <= target; i++) {
                // 遍历nums的所有元素,判断在哪一个集合中
                if (s >> i & 1) {
                    // nums[i]在s中
                    mul1 *= nums[i];
                } else {
                    mul2 *= nums[i];
                }
            }
            if (mul1 == target && mul2 == target) {
                return true;
            }
        }
        return false;
    }
};
```

**Gosper's Hack**:看看就行,有点难以理解了,记得用next_permutation()就行

```cpp
void GospersHack(int k, int n) {
    // 1. 初始化：最小的含k个1的二进制数（低位连续k个1）
    int cur = (1 << k) - 1;  // 例：k=2 → 0b11（3）；k=3 → 0b111（7）
    // 2. 枚举上限：不超过n位二进制数的范围（最大为(1<<n)-1）
    int limit = (1 << n);    
    // 3. 循环生成所有含k个1的n位二进制数
    while (cur < limit) {    
        // 【核心】当前cur是含k个1的n位二进制数，在此处使用它（如处理组合）
        // do something（例如：输出cur的二进制表示）
        
        // 4. 计算下一个含k个1的二进制数
        int lb = cur & -cur;    // 步骤1：获取cur中最低位的1（孤立出最低位1）
        int r = cur + lb;       // 步骤2：让最低位的1进位（突破连续1的块）
        // 步骤3：调整剩余的1到最低位，保持总个数为k
        cur = ((r ^ cur) >> (__builtin_ctz(lb) + 2)) | r;
        // 等价写法（避免依赖GCC内置函数）：
        // cur = (((r ^ cur) >> 2) / lb) | r;
    }
}

```

## oneCount

```cpp
int onesCount = __builtin_popcount(num);
```
