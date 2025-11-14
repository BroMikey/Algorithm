# 二分

为什么又又又是二分问题，因为每次开始做算法都要从二分开始复习。
[left,right]

**红蓝染色法:**

```plaintext
    将数组右边的元素染成红色，左边的元素染成蓝色。
    如果mid < target, 那么mid左边的元素染成蓝色,要寻找的target在(mid, r)
    如果mid > target, 那么mid右边的元素染成红色,要寻找的target在(l, mid)
    最后数组全部染色,找到答案。
```

同时注意,开区间写法需要-1,+1情况!

例如

```cpp
class Solution {
public:
  long long minimumTime(vector<int>& time, int totalTrips) {
    auto check = [&](long long x) -> bool {
      long long sum = 0;
      for (int t : time) {
        sum += x / t;
        if (sum >= totalTrips) {
          return true;
        }
      }
      return false;
    };
    int min_t = ranges::min(time);
    long long left = min_t - 1; // 循环不变量：check(left) 恒为 false
    long long right = 1LL * min_t * totalTrips; // 循环不变量：check(right) 恒为 true
    while (left + 1 < right) { // 开区间 (left, right) 不为空
      long long mid = left + (right - left) / 2;
        (check(mid) ? right : left) = mid;
    }
    // 此时 left 等于 right-1
    // check(left) = false 且 check(right) = true，所以答案是 right
    return right; // 最小的 true
  }
};
```

## 各种问题的转化 >,>=,<,<=

一句话,找到第一个符合条件的元素的迭代器,否则返回数组长度
注意=时的多情况即可.

lower_bound,返回第一个>=target的元素迭代器,

- 如果所有元素都`<target`|| 数组为空,返回end,即数组长度.通过l==nums.size来判断是否越界.
- 如果不存在target,返回第一个>target的元素迭代器,通过nums[l]==target来判断数组中是否存在

upper_bound,返回第一个>target的元素迭代器,

- 所有元素都<=target||数组为空,返回end,即数组长度

- `>target`的第一个数 upper_bound 或者>=target+1
- `>=target`lower_bound或者
- `<target`最后一个数`lower_bound(nums.begin(),nums.end(),target) - 1`
  > 例如5 7 7 8 8 10 ,找到<8的最后一个数字,即>=8的位置-1,即index(8)-1
- `<=target`的最后一个数`upper_bound(nums.begin(),nums.end(),target)`
  > 例如5 7 7 8 8 10 ,找到<=8的最后一个数字,即>8的位置-1,index(10)-1

## 边界表示含义

比如leetcode.2563问题中，寻找第一个>upper-nums[j]的数的下标r时，得到结果r表示[0,r-1]中的数字都<=upper-nums，那么r这一数字数值上等于[0, j]中<=upper-nums数字的数量。

在题目中要注意这种**含义与数值上**的对应！

## cpp标准库中的二分算法

**begin() 函数**:

- **返回值**:
    begin() 函数返回一个指向 std::vector 容器中第一个元素的迭代器。迭代器可看作是一种广义指针，它能让你遍历容器中的元素。
- **解引用操作**:
    若对 begin() 返回的迭代器使用 * 进行解引用操作，就能得到 std::vector 容器里的第一个元素的值。

**end() 函数**:

- **返回值**:
    end() 函数返回一个指向 std::vector 容器中最后一个元素之后位置的迭代器，也就是 “超尾” 迭代器。该迭代器不指向任何实际元素，主要用于界定容器的范围。
- **解引用操作**:
    对 end() 返回的迭代器进行解引用操作是未定义行为，因为它指向的是容器末尾之后的位置，没有实际元素。

**upper_bound**(nums.begin(), nums.begin() + j, upper)
返回第一个>lower的数字的迭代器,如果所有元素都不大于 value，则返回 last。

**lower_bound**(nums.begin(), nums.begin() + j, lower)
返回第一个>=lower的数字的迭代器,如果所有元素都不大于 value，则返回 last。

想要得到<lower的数字迭代器，只需要lower_bound返回值-1即可

对于寻找边界不容易时，或者不需要其他条件辅助判断时，选择标准库函数加快解题。

## 无序数组二分了解二分本质

**33.搜索旋转排序数组**:

```plaintext

    整数数组 nums 按升序排列，数组中的值 互不相同 。

    在传递给函数之前，nums 在预先未知的某个下标 k（0 <= k < nums.length）上进行了 旋转，使数组变为 [nums[k], nums[k+1], ..., nums[n-1], nums[0], nums[1], ..., nums[k-1]]（下标 从 0 开始 计数）。例如， [0,1,2,4,5,6,7] 在下标 3 处经旋转后可能变为 [4,5,6,7,0,1,2] 。

    给你 旋转后 的数组 nums 和一个整数 target ，如果 nums 中存在这个目标值 target ，则返回它的下标，否则返回 -1 。
```

为什么无序数组可以二分？
因为无序数组的旋转，使得数组的局部有序，从而可以使用二分。

二段性就行，每次都能判断答案在一个位置的左边或者右边就行了。

这道题的二段性是：

- 数组的局部有序，比如[4,5,6,7,0,1,2]，[4,5,6,7]和[0,1,2]都是局部有序的。
- 答案在一个位置的左边或者右边，比如[4,5,6,7,0,1,2]，答案在左边或者右边。
所以可以使用二分。

前情提要：153.寻找旋转排序数组中的最小值

**162.寻找峰值**:

```plaintext

    峰值元素是指其值严格大于左右相邻值的元素。
    给你一个整数数组 nums，找到峰值元素并返回其索引。数组可能包含多个峰值，在这种情况下，返回 任何一个峰值 所在位置即可。
    你可以假设 nums[-1] = nums[n] = -∞ 。
    你必须实现时间复杂度为 O(log n) 的算法来解决此问题。

这道题并没有顺序性，但是可以使用二分。
```

## 二分难点:如何知道这道题能使用二分

这四道题都是没有明确二分,需要自己构造二分的区间,基本上都是通过unordered_map来将某一值的下标存储起来,然后通过二分查询所需要的值.

**1146.快照数组**:

```plaintext

    实现支持下列接口的「快照数组」- SnapshotArray：
    SnapshotArray(int length) - 初始化一个与指定长度相等的 类数组 的数据结构。初始时，每个元素都等于 0。
    void set(index, val) - 会将指定索引 index 处的元素设置为 val。
    int snap() - 获取该数组的快照，并返回快照的编号 snap_id（快照号是调用 snap() 的总次数减去 1）。
    int get(index, snap_id) - 根据指定的 snap_id 选择快照，并返回该快照指定索引 index 的值。
```

使用`unordered_map<int,vector<pair<int,int>>>`来存储每一个下标的历史id对应的值,然后

**2070. 每一个查询的最大美丽值**:

```plaintext

    给你一个二维整数数组 items ，其中 items[i] = [pricei, beautyi] 分别表示每一个物品的 价格 和 美丽值 。

    同时给你一个下标从 0 开始的整数数组 queries 。对于每个查询 queries[j] ，你想求出价格小于等于 queries[j] 的物品中，最大的美丽值 是多少。如果不存在符合条件的物品，那么查询的结果为 0 。

    请你返回一个长度与 queries 相同的数组 answer，其中 answer[j]是第 j 个查询的答案。
```

示例 1 的 `items=[[1,2],[3,2],[2,4],[5,6],[3,5]]`，将其按照 price 从小到大排序，得
`[[1,2],[2,4],[3,2],[3,5],[5,6]]`

然后原地计算其 beauty 的前缀最大值，得
`[[1,2],[2,4],[3,4​],[3,5],[5,6]]`

注意其中 `[3,2]` 变成了 `[3,4]`，这里的 4 就是前三个物品的最大 beauty，即 `max(2,4,2)=4`。

算好前缀最大值后，所有 `price≤q` 的物品的最大 `beauty`，就保存在满足 `price≤q` 的最右边的那个物品中！

**2080. 区间内查询数字的频率**:

```plaintext

    请你设计一个数据结构，它能求出给定子数组内一个给定值的 频率 。
    子数组中一个值的 频率 指的是这个子数组中这个值的出现次数。

    请你实现 RangeFreqQuery 类：
      RangeFreqQuery(int[] arr) 用下标从 0 开始的整数数组 arr 构造一个类的实例。
      int query(int left, int right, int value) 返回子数组 arr[left...right] 中 value 的 频率 。
      一个 子数组 指的是数组中一段连续的元素。arr[left...right] 指的是 nums 中包含下标 left 和 right 在内 的中间一段连续元素。
```

对于 arr 中的每个数，计算其在 arr 中的出现位置（下标）。例如 arr=[1,2,1,1,2,2]，其中数字 2 的下标为 [1,4,5]。

知道了下标，那么对于 query 来说，问题就变成了：

```plaintext

    下标列表中，满足 left≤i≤right 的下标 i 的个数。
```

例如 query(3,5,2)，由于数字 2 的下标列表 [1,4,5] 中的下标 4 和 5 都在区间 [3,5] 中，所以返回 2。

**重点思想**:把下标列表记作数组 a，由于 a 是有序数组，我们可以用二分查找快速求出：

```plaintext

    a 中的第一个 ≥left 的数的下标，设其为 p。如果不存在，则 p 等于 a 的长度。
    a 中的第一个 >right 的数的下标，设其为 q。如果不存在，则 q 等于 a 的长度。
```

a 中的下标在 [p,q−1] 内的数都是满足要求的，这有 q−p 个。特别地，如果 a 中没有满足要求的下标，那么 q−p=0，这仍然是正确的。

3488.距离最小相等元素查询
这道题神人能想出来这种思路,[灵神](https://leetcode.cn/problems/closest-equal-element-queries/solutions/3613906/er-fen-cha-zhao-jian-ji-xie-fa-pythonjav-516v/)

## 二分答案

模板
1011.在 D 天内送达包裹的能力

```cpp
class Solution {
 public:
  int shipWithinDays(vector<int>& weights, int days) {
    // check函数
    std::function<bool(int)> check = [&](int m) -> bool {
      int sum = 0, day_cnt = 1;
      for (auto w : weights) {
        if (w > m) return false;
        sum += w;
        if (sum > m) {
          sum = w;
          day_cnt++;
        }
        if (day_cnt > days) return false;
      }
      return true;
    };
    int n = weights.size();
    //边界的确定,要使right一定能包含所有的情况,left也要为已知的最大左边界
    int left = *max_element(weights.begin(), weights.end()) - 1,
        right = accumulate(weights.begin(), weights.end(), 0) + 1;
    printf("left = %d, right = %d", left, right);
    // 二分的红蓝染色法
    while (left + 1 < right) {
      int mid = left + (right - left) / 2;
      (check(mid) ? right : left) = mid;
    }

    // left+1==right,此时check(left)false,check(right)true.
    return right;
  }
};
```

### 最大最小写法区别

在练习时，请注意「求最小」和「求最大」的二分写法上的区别。

「求最小」和二分查找求「排序数组中某元素的第一个位置」是类似的，按照红蓝染色法，左边是不满足要求的（红色），**右边则是满足要求的（蓝色）**。

「求最大」的题目则相反，**左边是满足要求的（蓝色）**，右边是不满足要求的（红色）。这会导致二分写法和上面的「求最小」有一些区别。

以开区间二分为例：

```plaintext

    求最小：check(mid) == true 时更新 right = mid，反之更新 left = mid，最后返回 right。
    求最大：check(mid) == true 时更新 left = mid，反之更新 right = mid，最后返回 left。
```

对于开区间写法，简单来说 check(mid) == true 时更新的是谁，最后就返回谁。相比其他二分写法，开区间写法不需要思考加一减一等细节，个人推荐使用开区间写二分。

### 二分答案边界

要看题目给出的数值关系,来确定边界条件,而不是直接根据自己经验判断(题目条件不一样情况下,经验不适用)

### 给出范围是否包含某一数组

例如475.供暖器

```plaintext

    冬季已经来临。 你的任务是设计一个有固定加热半径的供暖器向所有房屋供暖。
    在加热器的加热半径范围内的每个房屋都可以获得供暖。
    现在，给出位于一条水平线上的房屋 houses 和供暖器 heaters 的位置，请你找出并返回可以覆盖所有房屋的最小加热半径。
    注意：所有供暖器 heaters 都遵循你的半径标准，加热的半径也一样。

    示例 1:
    输入: houses = [1,2,3], heaters = [2]
    输出: 1
    解释: 仅在位置 2 上有一个供暖器。如果我们将加热半径设为 1，那么所有房屋就都能得到供暖。
```

检查根据heaters范围是否包含所有houses,可以遍历houses,然后找到合适的heaters,检查该heaters的范围是否包含该house

```cpp  20
class Solution {
 public:
  int findRadius(vector<int>& houses, vector<int>& heaters) {
    int n = houses.size(), m = heaters.size();
    sort(houses.begin(), houses.end());
    sort(heaters.begin(), heaters.end());
    std::function<bool(int)> check = [&](int r) -> bool {
      for (int i = 0, j = 0; i < n; i++) {
        // 双指针,一个指向house,一个用来找到合适的heater
        while (j < m && heaters[j] + r < houses[i]) j++;
        if (j < m && heaters[j] - r <= houses[i] && heaters[j] + r >= houses[i])
          continue;
        // 满足条件可以直接遍历下一个
        return false;
      }
      return true;
    };
    int left = -1, right = max(heaters.back() + 1, houses.back() + 1);
    while (left + 1 < right) {
      int mid = left + (right - left) / 2;
      (check(mid) ? right : left) = mid;
    }
    return right;
  }
};
```

### 处理数组中相同元素

- 存储相同元素的下标,分组处理

- 存储相同元素子数组的长度
    > 对于这种情况,如果要求子数组的数量,比如长度为k的数组中长度为m的子数组一共有k-m+1个,这样可以减少逐个遍历的情况.2982

### 最大化最小值

看到「最大化最小值」或者「最小化最大值」就要想到二分答案，这是一个固定的套路。

### 最小化最大值

## 处理方法

### 分组二分

对于求解不同组的综合问题,可以将不同组的元素分别处理,然后再将结果合并.
2861. 最大合金数量

```cpp
class Solution {
public:
  int maxNumberOfAlloys(int n, int k, int budget,
                    vector<vector<int>>& composition, vector<int>& stock,
                    vector<int>& cost) {
  int ans = 0;
  int mx = ranges::min(stock) + budget;
  // 对不同的组分别处理,然后再合并结果
  for (auto& comp : composition) {
    function<bool(long long)> check = [&](long long m) {
      long long money = 0;
      for (int i = 0; i < n; i++) {
        if (stock[i] < comp[i] * m) {
          money += (comp[i] * m - stock[i]) * cost[i];
          if (money > budget)
            return false;
        }
      }
      return true;
    };
    int left = ans, right = mx+1;
    while (left + 1 < right) {
      int mid = left + (right - left) / 2;
      (check(mid) ? left : right) = mid;
    }
    ans = left;// left+1==right,此时check(left)false,check(right)true.
  }
  return ans;
  }
};
```

### 浮点二分

使用固定循环次数来替代left,right大小关系

[3453.分割正方形](https://leetcode.cn/problems/separate-squares-i/?source=vscode)

```cpp
class Solution {
public:
    double separateSquares(vector<vector<int>>& squares) {
        long long tot_area = 0;
        int max_y = 0;
        for (auto& sq : squares) {
            int l = sq[2];
            tot_area += 1LL * l * l;
            max_y = max(max_y, sq[1] + l);
        }

        auto check = [&](double y) -> bool {
            double area = 0;
            for (auto& sq : squares) {
                double yi = sq[1];
                if (yi < y) {
                    double l = sq[2];
                    area += l * min(y - yi, l);
                }
            }
            return area >= tot_area / 2.0;
        };

        double left = 0, right = max_y;
        for (int i = 0; i < 47; i++) {
            double mid = (left + right) / 2;
            (check(mid) ? right : left) = mid;
        }
        return (left + right) / 2; // 区间中点误差小
    }
};
```
