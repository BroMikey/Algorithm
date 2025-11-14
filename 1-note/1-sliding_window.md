# 滑动窗口

## 定长滑动窗口

### 三步套路

**入-更新-出**:

1. **入**：下标为 i 的元素进入窗口，更新相关统计量。如果 i < k−1 则重复第一步。
    > 这里是因为窗口大小为k，所以需要先入k-1个元素，才能更新答案。
2. **更新**：更新答案。一般是更新最大值/最小值。
3. **出**：下标为 i−k+1 的元素离开窗口，更新相关统计量。

这里更新答案和移动窗口要看具体要求, 一般来说是先移动窗口,再更新答案

```mermaid
graph TD
A[初始化] --> B[初始化窗口]
B --> C[更新窗口]
C --> D[更新答案]
D --> E[判断是否需要移动窗口]
E --> F[移动窗口]
F --> C
E --> G[结束]
```

### 双倍数组/取模解决环形数组和循环数组问题

- **环形数组**：遍历到最后一个元素，需要回到第一个元素的情况
- **将首元素移至末尾**：数组可以将首元素移至末尾的操作，那么数组执行此操作后的所有情况即是双倍数组在n长度的窗口。
- **取模**: 循环数组问题也可以使用取模来解决, 同时首位相连问题一般也用正难则反来解决

### map解决记录重复度问题

如果对重复有需求，创建一个`unordered_map<type, int>`，存储窗口内元素的个数。入时使用`cnt[s[i]]++`，出时使用`cnt[s[i-k+1]]--`，**注意删除**时需要判断是否为0。

```cpp
long long maxSum(vector<int> &nums, int m, int k) {
    unordered_map<int, int> cnt;
    long long sum = 0, res = 0;
    for (int i = 0; i < nums.size(); i++) {
        sum += nums[i];
        cnt[nums[i]]++;// 入
        if (i < k - 1) {// 为什么是k-1而不是k?因为i从0开始，i+1的数值等于窗口大小，所以i=k-1时，窗口大小为k，此时需要更新答案。
            if (cnt.size() >= m) {
                res = max(res, sum);//同时注意题目中对窗口中重复度的要求
            }
            continue;
        }
        if (cnt.size() >= m) {
            res = max(res, sum); // 更新答案，注意当有负数时，初始化res为INT_MIN
        }
        sum -= nums[i - k + 1];// 出。 注意这里是i+1-k，此处是出，出的时候窗口长度仍是k，i+1数值上等于窗口长度，也就是当前指向的是窗口中第i+1个元素，往前数k个就是窗口的第一个元素，即i+1-k
        cnt[nums[i - k + 1]]--;
        if (cnt[nums[i - k + 1]] == 0) {
            cnt.erase(nums[i - k + 1]);
        }
    }
    return res;
}
```

### map比较解决判断是否包含问题/是否是一个子排列 && O(1)优化

- 可以使用两个`unordered_map<type, int>`，一个存储窗口内元素的个数，一个存储目标元素的个数。写一个check函数，判断窗口内元素的个数是否等于目标元素的个数。

```cpp
bool check(unordered_map<char, int> &cnt, unordered_map<char, int> &target) {
    for (auto &[k, v] : target) {
        if (cnt[k] < /*或者是!=*/ v) {
            return false;
        }
    }
    return true;
}
```

- 可以使用一个`unordered_map<type, int> cnt`,来存储其中不同元素的个数,同时使用一个变量`less`存储元素种类的个数,滑动时,遇到一个元素,就将`cnt[s[r]]--`,如果`cnt[s[r]]==0`,则`less--`,在移出元素时,如果`cnt[s[l]]==0`,则`less++`,同时`cnt[s[l]]++`.这样就可以在O(1)的时间复杂度内判断窗口内元素的个数是否等于目标元素的个数。

```cpp
class Solution {
public:
    string minWindow(string s, string t) {
        int m = s.length();
        int ans_left = -1, ans_right = m;
        int cnt[128]{};
        int less = 0;
        for (char c : t) {
            if (cnt[c] == 0) {
                // 每次一个新的c,都会less++
                less++; // 有 less 种字母的出现次数 < t 中的字母出现次数
            }
            cnt[c]++;
        }

        int left = 0;
        for (int right = 0; right < m; right++) { // 移动子串右端点
            char c = s[right]; // 右端点字母
            cnt[c]--; // 右端点字母移入子串
            if (cnt[c] == 0) {
                // 原来窗口内 c 的出现次数比 t 的少，现在一样多
                less--;
            }
            while (less == 0) { // 涵盖：所有字母的出现次数都是 >=
                if (right - left < ans_right - ans_left) { // 找到更短的子串
                    ans_left = left; // 记录此时的左右端点
                    ans_right = right;
                }
                char x = s[left]; // 左端点字母
                if (cnt[x] == 0) {
                    // x 移出窗口之前，检查出现次数，
                    // 如果窗口内 x 的出现次数和 t 一样，
                    // 那么 x 移出窗口后，窗口内 x 的出现次数比 t 的少
                    less++;
                }
                cnt[x]++; // 左端点字母移出子串
                left++;
            }
        }
        return ans_left < 0 ? "" : s.substr(ans_left, ans_right - ans_left + 1);
    }
};

```

**使用o(n)遍历**:

对于子序列问题,如果使用map需要频繁创建和修改,可以使用直接遍历比对

```cpp
bool is_sub(string s, string t) {
    int j = 0;
    for (char& c : s) {
        if (c == t[j]) {
            j++;
        }
    }
    return j == t.size();
}
int maximumRemovals(string s, string p, vector<int>& removable) {
    auto check = [&](int k) {
        string tmp(s);
        for (int i = 0; i < k; i++) {
                tmp[removable[i]] = '0';
            }
        return is_sub(tmp, p);
    };

    int l = 0;
    int r = removable.size();
    while (l <= r) {
        int mid = l + (r - l) / 2;
        if (check(mid)) {
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return r;
}
```

上面is_sub代码就是,如果因为对字符串的修改不是连续的,如果每次都使用cnt来存储,会增加特别多耗时

### 数组中每个元素是一个范围

这道题中每个元素表示的是砖块的起始位置可终止位置,类似3439题,但3439具体使用的是范围之外的位置,而这道题需要同时使用每个元素的位置,以及元素之间的空隙.如果数组中每个元素比较小,还可以直接使用数组来根据范围存储

2271.毯子覆盖的最多白色砖块数

```plaintext
给你一个二维整数数组 tiles ，其中 tiles[i] = [li, ri] ，表示所有在 li <= j <= ri 之间的每个瓷砖位置 j 都被涂成了白色。
同时给你一个整数 carpetLen ，表示可以放在 任何位置 的一块毯子。
请你返回使用这块毯子，最多 可以盖住多少块瓷砖。
示例 1：
输入：tiles = [[1,5],[10,11],[12,18],[20,25],[30,32]], carpetLen = 10
输出：9
解释：将毯子从瓷砖 10 开始放置。
总共覆盖 9 块瓷砖，所以返回 9 。
注意可能有其他方案也可以覆盖 9 块瓷砖。
可以看出，瓷砖无法覆盖超过 9 块瓷砖。
```

```cpp
//此解法为遍历左端点,分析右端点的的位置1.毯子右端点在砖块内部 2.毯子右端点不在砖块内部
int maximumWhiteTiles(vector<vector<int>> &tiles, int carpetLen) {
    int n = tiles.size();
    sort(tiles.begin(), tiles.end());
    int cover = 0, ans = 0;
    for (int left = 0, right = 0; left < n; left++) {
        while (right < n && tiles[right][1] - tiles[left][0] + 1 <= carpetLen){
            // 保证窗口长度为小于等于毯子长度的最大覆盖(其实就是窗口长度等于毯子长度,不过有一部分在砖块外面)
            cover += tiles[right][1] - tiles[right][0] + 1; // 覆盖的砖块数
            right++;
        } // 入

        if (right < n && tiles[left][0] + carpetLen > tiles[right][0]) {
            // 毯子右端点在砖块内部, ans更新为完全覆盖的砖块数+覆盖一部分的砖块数
            ans = max(ans, cover + carpetLen - (tiles[right][0] -
            tiles[left][0]));
            // 更新
        } else {
            // 毯子右端点不在砖块内部,ans更新为完全覆盖的砖块数
            ans = max(ans, cover);
        }

        if (ans == carpetLen)
            return ans; // 已经达到最大,直接返回

        cover -= tiles[left][1] - tiles[left][0] + 1; // 出,将最左边的砖块移除
    }
    return ans;
}
```

```cpp
//此解法为遍历右端点,分析左端点的的位置1.毯子左端点在砖块内部 2.毯子左端点不在砖块内部
int maximumWhiteTiles(std::vector<std::vector<int>> &tiles, int carpetLen) {
    int maxLen = 0;
    int curLen = 0;
    std::sort(tiles.begin(), tiles.end());
    int n = tiles.size();
    for (int left = 0, right = 0; right < n; ++right) {
        // right 瓷砖组滑入 增加长度
        curLen += tiles[right][1] - tiles[right][0] + 1;
        // left 瓷砖组不在毯子下 需要滑出 直到瓷砖覆盖到left瓷砖组
        while (tiles[left][1] <= tiles[right][1] - carpetLen) {
            // 删减 滑动出的瓷砖组 长度
            curLen -= tiles[left][1] - tiles[left][0] + 1;
            ++left;
        }
        // 每次滑动时 left 瓷砖组可能会存在 毯子覆盖不全的情况 覆盖到 [right][1] -
        // carpetLen + 1 位置 即需要去掉 空出的长度
        maxLen =
            std::max(maxLen, curLen - std::max(0, tiles[right][1] - carpetLen + 1 - tiles[left][0]));
    }
    return maxLen;
}
```

### 进阶

题目中不给出滑动所需的数组，也不给出滑动窗口的大小，需要自己根据题目信息分析。

#### 需要转化为滑动窗口的题

这类题型需要自己找出用什么滑动，滑动的长度是多少，滑动的条件是什么。

##### 3439.重新安排会议得到最多空余时间 I

```plaintext
给你一个整数 eventTime 表示一个活动的总时长，这个活动开始于 t = 0 ，结束于 t = eventTime 。

同时给你两个长度为 n 的整数数组 startTime 和 endTime 。它们表示这次活动中 n 个时间 没有重叠 的会议，其中第 i 个会议的时间为 [startTime[i], endTime[i]] 。

你可以重新安排 至多 k 个会议，安排的规则是将会议时间平移，且保持原来的 会议时长 ，你的目的是移动会议后 最大化 相邻两个会议之间的 最长 连续空余时间。

移动前后所有会议之间的 相对 顺序需要保持不变，而且会议时间也需要保持互不重叠。

请你返回重新安排会议以后，可以得到的 最大 空余时间。

注意，会议 不能 安排到整个活动的时间以外。
示例 1：

输入：eventTime = 5, k = 1, startTime = [1,3], endTime = [2,5]

输出：2
```

自己画图分析：对于题目中的会议，我们可以移动1个会议，就可以将相邻的两个会议的空闲时间合并，从而得到更大的空闲时间，一共可以移动k次，所以一共可以合并k + 1个空闲时间。

也即求k + 1长度窗口的最大空闲时间。空闲时间数组需要自己求得，一共n个会议，空闲时间数组长度为n + 1。

```cpp
int maxFreeTime(int eventTime, int k, vector<int> &startTime,
                vector<int> &endTime) {
    // 先将空闲时间抽象出一个数组
    vector<int> freetime(startTime.size() + 1, 0);
    freetime[0] = startTime[0];
    freetime[startTime.size()] = eventTime - endTime[endTime.size() - 1];

    for (int i = 1; i < startTime.size(); ++i) {
        freetime[i] = startTime[i] - endTime[i - 1];
    }
    for (int i = 0; i < freetime.size(); ++i) {
        printf("%d ", freetime[i]);
    }
    // 然后就是在这个数组中选择k + 1个连续的数，使得这k + 1个数的和最大
    // 定长滑动窗口
    int s = 0, ans = 0;
    for (int i = 0; i < freetime.size(); i++) {
        s += freetime[i];

        if (i < k) {
            continue;
        }
        ans = max(ans, s);
        s -= freetime[i - k];
    }
    return ans;
}
  //这个题实在太精妙了，每次写到这种没有一点头绪模拟的题目，都感到头疼，毕竟直接写出答案很简单，可如何使用算法写出大脑中的模拟过程却非常困难。
```

##### 2134. 最少交换次数来组合所有的 1 II

```plaintext
交换 定义为选中一个数组中的两个 互不相同 的位置并交换二者的值。
环形数组 是一个数组，可以认为 第一个 元素和 最后一个 元素 相邻 。
给你一个 二进制环形 数组 nums ，返回在 任意位置 将数组中的所有 1 聚集在一起需要的最少交换次数。
示例 1：
输入：nums = [0,1,0,1,1,0,0]
输出：1
解释：这里列出一些能够将所有 1 聚集在一起的方案：
[0,0,1,1,1,0,0] 交换 1 次。
[0,1,1,1,0,0,0] 交换 1 次。
[1,1,0,0,0,0,1] 交换 2 次（利用数组的环形特性）。
无法在交换 0 次的情况下将数组中的所有 1 聚集在一起。
所以需要的最少交换次数为 1 。
```

这题又没有思路，直接看题解，果然茅舍顿开。
对于一个数组，想要将所有的1聚集在一起，就只需要统计数组中1的个数cnt，然后再这个cnt长度的窗口中有多少需要交换的0即可。

环形数组按照套路直接复制。

```cpp
int minSwaps(vector<int> &nums) {
    // 本题还是没忍住看了题解，主要是实在没思路。看了题解后茅舍顿开，醍醐灌顶。
    // 想要把1都放在一起，那么就需要统计1的个数，然后在1个数长度的窗口内，统计0的个数，取最小值即可。
    // 但是本题是环形数组，所以需要将数组复制一份，然后在原数组的基础上再加上一份，这样就可以保证窗口内的0的个数是正确的。

    int n = nums.size();
    int cnt = 0;
    for (int i = 0; i < n; i++) {
        cnt += nums[i];
    }
    if (cnt == 0 || cnt == n) {
        return 0;
    }
    vector<int> doubleNums = nums;
    doubleNums.insert(doubleNums.end(), nums.begin(), nums.end());
    int s = 0, ans = INT_MAX;
    for (int i = 0; i < n + cnt; i++) {
        s += 1 - doubleNums[i];
        //   printf("i: %d, s: %d\n", i, s);
        if (i < cnt - 1) {
            continue;
        }
        ans = min(ans, s);
        s -= 1 - doubleNums[i - (cnt - 1)];
        //   printf("i: %d, s: %d\n", i, s);
    }
    return ans;
}
```

## 2156 2953 1016(题的分数太高了,以后再看)

## 不定长滑动窗口

不定长滑动窗口主要分为三类：**求最长子数组**，**求最短子数组**，以及**求子数组个数**。

### 套路

本来想写点什么套路的，但写了一题发现就那样，主要还是看自己对运行过程的模拟，注意边界条件即可。

**入-出-更新**:

```cpp
//外层循环扩展右边界，内层循环扩展左边界
for (int l = 0, r = 0 ; r < n ; r++) {
 //当前考虑的元素
    while (l <= r && check()) {//区间[left,right]不符合题意
        //扩展左边界
    }
    //区间[left,right]符合题意，统计相关信息
}
```

#### 求最长子数组

具体细节看以下几个细分出的几个章节

#### 求最短子数组

题有点阴
可以想一下以下两道hard题的思路

**76.最小覆盖子串**:

```plaintext

题目描述：给定两个字符串 s 和 t ，请你找出 s 中包含 t 所有字符的最小子串。如果不存在这样的子串，则返回空字符串 ""。

示例：输入：s = "ADOBECODEBANC", t = "ABC"
输出："BANC"
```

**632.最小区间**:

```plaintext

你有 k 个 非递减排列 的整数列表。找到一个 最小 区间，使得 k 个列表中的每个列表至少有一个数包含在其中。
我们定义如果 b-a < d-c 或者在 b-a == d-c 时 a < c，则区间 [a,b] 比 [c,d] 小。

示例 1：
输入：nums = [[4,10,15,24,26], [0,9,12,20], [5,18,22,30]]
输出：[20,24]
解释： 
列表 1：[4, 10, 15, 24, 26]，24 在区间 [20,24] 中。
列表 2：[0, 9, 12, 20]，20 在区间 [20,24] 中。
列表 3：[5, 18, 22, 30]，22 在区间 [20,24] 中。
```

#### 求子数组个数

##### 越长越合法

1358.包含所有三种字符的子字符串数目

```plaintext
给你一个字符串 s ，它只包含三种字符 a, b 和 c 。
请你返回 a，b 和 c 都 至少 出现过一次的子字符串数目。
示例 1：

输入：s = "abcabc"
输出：10
解释：包含 a，b 和 c 各至少一次的子字符串为 "abc", "abca", "abcab", "abcabc", "bca", "bcab", "bcabc", "cab", "cabc" 和 "abc" (相同字符串算多次)。
```

从小到大枚举子串右端点 right，同时用哈希表/数组统计每种字母的出现次数。如果子串符合要求（三种字母都至少出现一次），则右移左端点 left，直到不符合要求为止。

内层循环结束后，[left,right] 这个子串是**不满足**题目要求的，但在退出循环之前的最后一轮循环，[left−1,right] 是满足题目要求的。由于子串越长，越能满足题目要求，所以除了 [left−1,right]，还有 [left−2,right],[left−3,right],…,[0,right] 都是满足要求的。也就是说，当右端点固定在 right 时，左端点在 0,1,2,…,left−1 的所有子串都是满足要求的，这一共有 left 个，加到答案中。ans+=left 简直精髓,神之一手。

同时,写的时候可能有些疑问,退出内部循环后,其实[left, right]是不符合要求的,如果此刻不管怎么向右移动,都是在寻找更长的子串,每次右边变长都会加一次left.具体2799. 统计完全子数组的数目

```cpp
class Solution {
public:
    int numberOfSubstrings(string s) {
        int n = s.size();
        int ans = 0, cnt[3] = {0, 0, 0};
        for (int left = 0, right = 0; right < n; right++) {
            cnt[s[right] - 'a']++;
            while (cnt[0] && cnt[1] && cnt[2]) {
                // printf("left = %d, right = %d, ans = %d, s[left] = %c\n", left,
                // right, ans, s[left]);
                cnt[s[left++] - 'a']--;
            }
            ans += left;// 精髓!!!
        }
        return ans;
    }
};
```

##### 越短越合法

内层循环结束后，[left,right] 这个子数组是满足题目要求的。由于子数组越短，越能满足题目要求，所以除了 [left,right]，还有 [left+1,right],[left+2,right],…,[right,right] 都是满足要求的。也就是说，当右端点固定在 right 时，左端点在 left,left+1,left+2,…,right 的所有子数组都是满足要求的，这一共有 right−left+1 个，加入答案。

3258.统计满足 K 约束的子字符串数量 I

```plaintext

    给你一个 二进制 字符串 s 和一个整数 k。

    如果一个 二进制字符串 满足以下任一条件，则认为该字符串满足 k 约束：

    字符串中 0 的数量最多为 k。
    字符串中 1 的数量最多为 k。
    返回一个整数，表示 s 的所有满足 k 约束 的子字符串的数量。
```

```cpp
class Solution {
public:
    int countKConstraintSubstrings(string s, int k) {
        int cnt[2] = {0, 0};
        int n = s.size();
        int ans = 0;
        for (int left = 0, right = 0; right < n; right++) {
            cnt[s[right] - '0']++;
            while (cnt[0] > k && cnt[1] > k) {
                cnt[s[left] - '0']--;
                left++;
            }
            //   printf("left=%d, right=%d, ans=%d\n", left, right, ans);
            ans += right - left + 1;
        }
        return ans;
    }
};
```

##### 恰好k个合法

例如，要计算有多少个元素和恰好等于 k 的子数组，可以把问题变成：

```plaintext

计算有多少个元素和 ≥k 的子数组。
计算有多少个元素和 >k，也就是 ≥k+1 的子数组。
```

答案就是元素和 ≥k 的子数组个数，减去元素和 ≥k+1 的子数组个数。这里把 > 转换成 ≥，从而可以把滑窗逻辑封装成一个函数 f，然后用 f(k) - f(k + 1) 计算，无需编写两份滑窗代码。

总结：「恰好」可以拆分成两个「至少」，也就是两个「越长越合法」的滑窗问题。

注：也可以把问题变成 ≤k 减去 ≤k−1（两个至多）。可根据题目选择合适的变形方式。

注：也可以把两个滑动窗口合并起来，维护同一个右端点 right 和两个左端点 left1​ 和 left2​，我把这种写法叫做三指针滑动窗口。

**为什么恰好型滑动窗口需要拆分成 >= k 和 >= k + 1 两种情况做减法呢？不能直接将滑动的条件固定为 == k 吗？**
    恰好等于 k 的左指针是一个在数组中间的范围，需要用两个左指针表示。拆开看就是两个至少或者两个至多的问题。
  
md,人怎么能这么聪明

### 同时记录两个剩余量

求 answerKey 的一个最长子串，至多包含 k 个 T 或者至多包含 k 个 F。

如果 T 和 F 的出现次数都超过 k，那么必须不断移动左端点 left，同时减少 answerKey[left] 的出现次数，直到 T 和 F 的出现次数至少有一个 ≤k。

```cpp
class Solution {
public:
    int maxConsecutiveAnswers(string answerKey, int k) {
        int ans = 0, left = 0, cnt[2]{};
        for (int right = 0; right < answerKey.length(); right++) {
            cnt[answerKey[right] >> 1 & 1]++; // 由于 T 和 F 的 ASCII 值除以 2 后的奇偶性不同，也就是它们二进制的次低位不同，可以改为统计二进制次低位。
            while (cnt[0] > k && cnt[1] > k) { // 
                cnt[answerKey[left++] >> 1 & 1]--;
            }
            ans = max(ans, right - left + 1);
        }
        return ans;
    }
};
```

### 分组滑窗

将相同的元素放在一起,然后对每个分组进行滑窗

**2831. 找出最长等值子数组**:

```plaintext
给你一个下标从 0 开始的整数数组 nums 和一个整数 k 。
如果子数组中所有元素都相等，则认为子数组是一个 等值子数组 。注意，空数组是 等值子数组 。
从 nums 中删除最多 k 个元素后，返回可能的最长等值子数组的长度。
子数组 是数组中一个连续且可能为空的元素序列。
示例 1：
输入：nums = [1,3,2,3,1,3], k = 3
输出：3
解释：最优的方案是删除下标 2 和下标 4 的元素。
删除后，nums 等于 [1, 3, 3, 3] 。
最长等值子数组从 i = 1 开始，到 j = 3 结束，长度等于 3 。
可以证明无法创建更长的等值子数组。
```

```cpp
class Solution {
public:
  // 分组滑动窗口,神人解法
    int longestEqualSubarray(vector<int> &nums, int k) {
        // 先写常规分组滑窗
        int n = nums.size();
        vector<vector<int>> groups(n + 1);
        for (int i = 0; i < n; i++) {
            groups[nums[i]].push_back(
                i); // 可以直接这样的前提是 nums[i] < nums.length
        }
        int ans = 0;
        for (auto &group : groups) {// 遍历每个分组
            for (int left = 0, right = 0; right < group.size(); right++) {
                while (group[right] - group[left] + 1 - (right - left + 1) > k) {
                // group[right] - group[left] + 1 是当前滑窗的长度
                // right - left + 1 是当前滑窗中相同元素的个数
                // 两者相减就是需要删除的元素个数, 大于k就需要收缩左边界
                    left++;
                }
                ans = max(ans, right - left + 1);
            }
        }
        return ans;
    }
}
```

此题也能直接滑窗.思路是使用cnt记录当前滑窗中相同元素的个数,当窗口长度减去最大的相同元素个数,即需要删除的元素个数大于k时,需要收缩左边界.

```cpp
int longestEqualSubarray(vector<int> &nums, int k) {
    int maxfreq = 0;
    unordered_map<int, int> cnt;
    for (int right = 0, left = 0; right < nums.size(); right++) {
        cnt[nums[right]]++;// 入
        maxfreq = max(maxfreq, cnt[nums[right]]); // 更新
        if (right - left + 1 - maxfreq > k) {// 出
            cnt[nums[left]]--;
            left++;
        }
    }
    return maxfreq;
}
```

### 范围滑窗

数组中每个元素需要使用的是关于该数的一个范围,然后求解一个最大频数类的题目,复习可以思考一下以下几道题的思路.

**1838. 最高频元素的频数**:

```plaintext

元素的 频数 是该元素在一个数组中出现的次数。
给你一个整数数组 nums 和一个整数 k 。在一步操作中，你可以选择 nums 的一个下标，并将该下标对应元素的值增加 1 。
执行最多 k 次操作后，返回数组中最高频元素的 最大可能频数 。

示例 1：
输入：nums = [1,2,4], k = 5
输出：3
解释：对第一个元素执行 3 次递增操作，对第二个元素执 2 次递增操作，此时 nums = [4,4,4] 。
4 是数组中最高频元素，频数是 3 。
提示:排序,差分
```

**2779. 数组的最大美丽值**:

```plaintext

给你一个下标从 0 开始的整数数组 nums 和一个 非负 整数 k 。
在一步操作中，你可以执行下述指令：
在范围 [0, nums.length - 1] 中选择一个 此前没有选过 的下标 i 。
将 nums[i] 替换为范围 [nums[i] - k, nums[i] + k] 内的任一整数。
数组的 美丽值 定义为数组中由相等元素组成的最长子序列的长度。
对数组 nums 执行上述操作任意次后，返回数组可能取得的 最大 美丽值。
注意：你 只 能对每个下标执行 一次 此操作。
数组的 子序列 定义是：经由原数组删除一些元素（也可能不删除）得到的一个新数组，且在此过程中剩余元素的顺序不发生改变。

示例 1：
输入：nums = [4,6,1,3], k = 2
输出：3
解释：在这个示例中，我们执行下述操作：
- 选择下标 1 ，将其替换为 4（从范围 [4,8] 中选出），此时 nums = [4,4,1,3] 。
- 选择下标 3 ，将其替换为 4（从范围 [0,4] 中选出），此时 nums = [4,4,1,4] 。  
执行上述操作后，数组的美丽值是 3（子序列由下标 0 、1 、3 对应的元素组成）。
我们无法使数组的美丽值超过 3 。
提示:排序, 交集
```

## 2106,2555,2009,1610,2781,3411,3413,2968,1040,395,1763以后再写

2106.摘水果 2062

2555.两个线段获得的最多奖品 2081

2009.使数组连续的最少操作数 2084

1610.可见点的最大数目 2147

2781.最长合法子字符串的长度 2204

3411.最长乘积等价子数组 非暴力做法约 2300

3413.收集连续 K 个袋子可以获得的最多硬币数量 2374

2968.执行操作使频率分数最大 2444

1040.移动石子直到连续 II 2456

395.至少有 K 个重复字符的最长子串

1763.最长的美好子字符串 非暴力做法

## 825,2401,1156,424,438,1712

## tips-1

### 干扰信息

题目中并非所有条件或者给定数字都有用，需要自己分析题目。例如1297. 子串的最大出现次数，给的maxsize限制子串的最大长度，分析即可得出，如果长度长的串重复，那么他的子串重复次数一定大于等于他。所以题目给我们的maxSize是干扰项，我们只需要找到大于minSize的符合要求的字符串就好了。
