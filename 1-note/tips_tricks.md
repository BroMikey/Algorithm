# tips_tricks

## 思维

### 逆向思维 && **正难则反**

1423.可获得的最大点数

```markdown
几张卡牌 排成一行，每张卡牌都有一个对应的点数。点数由整数数组 cardPoints 给出。
每次行动，你可以从行的开头或者末尾拿一张卡牌，最终你必须正好拿 k 张卡牌。
你的点数就是你拿到手中的所有卡牌的点数之和。
给你一个整数数组 cardPoints 和整数 k，请你返回可以获得的最大点数。
```

此题目可以转换为：求解首位相加的最大值，那么中间数组一定连续，可以转化为求中间的最小值，即求连续的n-k个元素的最小值

1658.将 x 减到 0 的最小操作数

```markdown
    给你一个整数数组 nums 和一个整数 x 。每一次操作时，你应当移除数组 nums 最左边或最右边的元素，然后从 x 中减去该元素的值。请注意，需要 修改 数组以供接下来的操作使用。
    如果可以将 x 恰好 减到 0 ，返回 最小操作数 ；否则，返回 -1 。
    示例 1：
    输入：nums = [1,1,4,2,3], x = 5
    输出：2
    解释：最佳解决方案是移除后两个元素，将 x 减到 0 。
```

此题目可以转换为：求解首位相加等于x的最小数组长度，那么中间数组一定连续，可以转化为求中间等于总-x，即求中间的和等于sum(nums) - x的最大数组长度。

**one more thing**: 也可以换种思路，因为只能从头或尾取数，所以使用的数最多为前k个与后k个，初始化长度为2k的数组arrNew，将数组变成双倍，本题就变成了求arrNew中长度为k的子数组的最大和。
(想象一个长度为k的窗口，当多加一个尾部的数，就会少加一个头部的数，模拟实现了头尾选择)

[918.环形子数组的最大和](https://leetcode.cn/problems/maximum-sum-circular-subarray/solutions/2351107/mei-you-si-lu-yi-zhang-tu-miao-dong-pyth-ilqh/)

![灵神题解:一张图明白](https://pic.leetcode.cn/1689750394-drKSAI-lc918-c.png)

```cpp
class Solution {
public:
    int maxSubarraySumCircular(vector<int> &nums) {
        int max_s = INT_MIN; // 最大子数组和，不能为空
        int min_s = 0;       // 最小子数组和，可以为空
        int max_f = 0, min_f = 0, sum = 0;
        for (int x: nums) {
            // 以 nums[i-1] 结尾的子数组选或不选（取 max）+ x = 以 x 结尾的最大子数组和
            max_f = max(max_f, 0) + x;
            max_s = max(max_s, max_f);
            // 以 nums[i-1] 结尾的子数组选或不选（取 min）+ x = 以 x 结尾的最小子数组和
            min_f = min(min_f, 0) + x;
            min_s = min(min_s, min_f);
            sum += x;
        }
        return sum == min_s ? max_s : max(max_s, sum - min_s);
    }
};
```

### 取模运算在循环操作数组中的作用

1652.拆炸弹

```markdown
你有一个炸弹需要拆除，时间紧迫！你的情报员会给你一个长度为 n 的 循环 数组 code 以及一个密钥 k 。
为了获得正确的密码，你需要替换掉每一个数字。所有数字会 同时 被替换。

如果 k > 0 ，将第 i 个数字用 接下来 k 个数字之和替换。
如果 k < 0 ，将第 i 个数字用 之前 k 个数字之和替换。
如果 k == 0 ，将第 i 个数字用 0 替换。

由于 code 是循环的， code[n-1] 下一个元素是 code[0] ，且 code[0] 前一个元素是 code[n-1] 。
给你 循环 数组 code 和整数密钥 k ，请你返回解密后的结果来拆除炸弹！

示例 1：
输入：code = [5,7,1,4], k = 3
输出：[12,10,16,13]
```

对于此题，使用取模运算模拟循环过程。

```cpp
vector<int> decrypt(vector<int> &code, int k) {
    // 取模运算在循环操作数组中的作用
    // 对于一般的题，先手写一下模拟，总结一下模拟过程中的规律，不然只看描述来模拟过程很难想到简单化的模拟过程

    // 对于此题，手写模拟发现，k>0还是<0，窗口都是向右滑动，只不过滑动的起点不同，需要根据k的符号来决定滑动的起点

    if (k == 0)
    return vector<int>(code.size(), 0);
    int n = code.size();
    vector<int> res(n, 0);
    int r = k > 0 ? k + 1 : n;
    k = abs(k);
    int s = reduce(code.begin() + r - k, code.begin() + r);
    for (int i = 0; i < n; ++i) {
        res[i] = s;
        s += code[r % n] - code[(r - k) % n];// 取模运算模拟循环过程，当r = n时，r % n = 0，即窗口回到了数组的开头
        r++; // 窗口右移
        if (r == n)
        r = k;
        k = abs(k);
    }
    return res;
}
```

**one more thing**: 在循环操作数组中，到达末尾后，再重新操作数组的头部，此时可以也可以使用双倍数组，即将数组复制一份，然后使用下标来访问数组元素，这样就可以避免取模运算。

```cpp
vector<int> decrypt(vector<int> &code, int k) {
    // 取模运算在循环操作数组中的作用
    // 对于一般的题，先手写一下模拟，总结一下模拟过程中的规律，不然只看描述来模拟过程很难想到简单化的模拟过程

    // 使用双倍数组，可以不用取模运算，直接使用下标来访问数组元素
    int n = code.size();
    vector<int> res(n, 0);
    if (k == 0)
      return res;
    vector<int> doubleCode = code;
    doubleCode.insert(doubleCode.end(), code.begin(), code.end());
    int l = k > 0 ? 1 : n + k;
    k = abs(k);
    int s = reduce(doubleCode.begin() + l, doubleCode.begin() + l + k);
    for (int i = 0; i < n; ++i) {
      // printf("l = %d, k = %d, s = %d\n", l, k, s);
      res[i] = s;
      s += doubleCode[l + k] - doubleCode[l];
      l++;
    }
    return res; 
}
```

### 数组无序先想排序

- 子序列->顺序无影响->排序

### 至少,至多,恰好

### 分类讨论思想

比如[213.打家劫舍-ii](https://leetcode.cn/problems/house-robber-ii/solutions/2445622/jian-ji-xie-fa-zhi-jie-diao-yong-198-ti-qhvri/)
可以从第一家偷与不偷的不同角度讨论(这两种情况**包含的是全集**)

## 条件翻译

这一章节列出一些特殊的数值规范大小可能对应的解法.
临时字符串的频繁创建：临时字符串的频繁创建：

|条件|翻译|
|--|--|
| `1 <= nums[i]<= nums.length` | 对应可以使用长度为n的二维数组`arr[nums[i]]` |
| `i < j 且 arr[i] == arr[j]` | 参考`2537`，窗口中有`c`个`arr[i]`，那么入一个新的会添加`c`个好数组，出一个减少`c - 1`个 |
|子序列|一般是从数组中选取若干元素,不会修改相对顺序|
|求乘法最大或者绝对值最大|跟数字正负相关,同时记录子序列子数组的最大最小|
|对角线|对角线上遍历时, `i + j`为定值k(0->m + n - 2),同时可以根据k的奇偶判断方向|
|子数组的和|前缀和|

## 内存和时间优化

1. **临时字符串的频繁创建：**:

    对于操作对象是一个字符串的题目，可能会频繁的创建临时字符串，这时候可以考虑使用存储位置信息,最后时候在根据位置信息创建字符串。可以减少每次循环中字符串创建造成的内存消耗。

    例如:76.最小覆盖子串
    如果每次更新都创建一个新的字符串,会超出内存限制 ,使用ansL和ansR来记录最小覆盖子串的起始位置和结束位置,最后根据ansL和ansR来创建字符串,这样就可以避免每次循环中字符串创建造成的内存消耗。
  
2. **使用数学代替模拟**

    对于一些题目,可以使用数学方法来代替模拟,256这样可以减少时间复杂度
    例如:2875.无限数组的最短子数组

3. **使用引用来遍历数组**

比如以下代码如果不使用引用,会造成额外的时间开销

```cpp
for(auto &num:nums){

}
```

4.**use map instead of array**:

when the number range too wide , can use map to take place of array.

## 上取整下取整转换 避免ll转换

$ xy≥success$ 等价于 $ y≥⌈success/x​⌉。$

$ xy<=s$ 等价于 $ y<=⌊s/x​⌋ $

$⌈a/b⌉=⌊(a+b−1)/b​⌋=⌊(a−1)/b​⌋+1$

## 库函数的使用

### 自定义比较器

这里写一下如何记忆sort和priority_queue(优先队列、堆)的顺序

- sort排序，使用排序一般就是为了得到一个升序的序列，因此排序默认使用`less<T>()`
- priority_queue，优先队列，使用这一数据结构一般用法就是快速得到最大值，不过排序也默认使用`less<T>()`

这里就有了实现自己数据结构算法的写法，想要升序排序，就实现自己的`less<T>`（保证a < b为true），如果想要修改默认，就使用`greater<T>()`（实现a > b为true的函数或者结构体对象）

基本上用到的所有能传入比较的函数，默认都是`less<T>`，因此实现自己数据结构都只需要实现`less<T>`即可

对于自定义的有三种比较器

1. 自定义的结构体
2. 函数比较器
3. 函数对象比较器

对于每个比较器的使用，有些const是可以省略的，但是省略的不统一，这里都不省略反而减轻记忆负担

具体使用时，我们一般只在sort，lower_bound等函数中使用lambda传入函数比较器

在创建最小堆时使用函数对象比较器
比如

```cpp
std::sort(vec.begin(), vec.end(), [](const int & a, const int & b){
    return a < b;
})

// 3. 捕获外部变量（例如按与某个值的距离排序）
int pivot = 3;
std::sort(vec.begin(), vec.end(), [pivot](int a, int b) {
    return abs(a - pivot) < abs(b - pivot);  // 按与 pivot 的距离升序
});

struct CompareMinAge {
    bool operator()(const Person& a, const Person& b) const {
        // 返回true表示a的优先级低于b（即b应该排在前面）
        return a.age > b.age;
    }
};
    
// 使用自定义比较器声明最小堆
std::priority_queue<Person, std::vector<Person>, CompareMinAge> people;

```

#### 自定义结构体

```cpp
struct Str
{
    string s;
    bool operator < (const Str &str) const
    {
        return s.length() < str.s.length();
    }
};

int main()
{
    vector<Str> vec;
    for (int i = 0; i < 5; ++i)
    {
        Str s;
        cin >> s.s;
        vec.push_back(s);
    }
    stable_sort(vec.begin(), vec.end());
    return 0;
}
```

#### 函数比较器

有两种，一般使用lambda表达式来简化代码

```cpp
bool cmp(const string &s1, const string &s2) const
{
    return s1.length() < s2.length();
}

int main()
{
    vector<string> vec;
    for (int i = 0; i < 5; ++i)
    {
        string s;
        cin >> s;
        vec.push_back(s);
    }
    stable_sort(vec.begin(), vec.end(), cmp);
    // 传入的是函数

    stable_sort(vec.begin(), vec.end(), 
        [](const string &s1, const string &s2){
            return s1.length() < s2.length();
        });
        // 注意这里lambda不能捕获，即[]中为空
    return 0;
}
```

#### 函数对象比较器

注意两个const

```cpp
struct Cmper
{
    bool operator() (const string &s1, const string &s2) const
    {
        return s1.length() < s2.length();
    }
};

int main()
{
    vector<string> vec;
    for (int i = 0; i < 5; ++i)
    {
        string s;
        cin >> s;
        vec.push_back(s);
    }
    stable_sort(vec.begin(), vec.end(), Cmper());
    // 注意这里传入的是结构体对象（带有()）

    return 0;
}
```

### `sort()`

```cpp
sort(begin, end, [](const T& a, const T& b) { 
    return /* a 应该排在 b 前面的条件 */;
    // less为true
});
```

### `upper_bound()`, `lower_bound()`

```cpp
upper_bound(begin, end, value, [](const T& value, const T& element) { 
    // less为true
    return /* value 小于 element 的条件 */; 
});
```

### `max_element()`, `min_element()`

```cpp
max_element(begin, end, [](const T& a, const T& b) { 
    // less为true
    return /* a 比 b 小的条件 */; 
});
min_element(begin, end, [](const T& a, const T& b){
    // less为true
  return /* a 比 b 小的条件*/
})

```

### `next_permutation()`, `prev_permutation()`

```cpp
#include <algorithm>

std::vector<int> nums = {1, 2, 3};
bool has_next = std::next_permutation(nums.begin(), nums.end());
// nums 变为 {1, 3, 2}

bool has_prev = std::prev_permutation(nums.begin(), nums.end());
// nums 变回 {1, 2, 3}
```

### `insert()`

**return value**:

```markdown
vector/string：返回指向新插入元素的迭代器。
map/set：返回 std::pair<iterator, bool>
其中 bool 表示插入是否成功，iterator 指向已存在或新插入的元素。
```

```cpp
// 构造双倍数组
vector<int>nums={1,2,3};
nums.insert(nums.begin(),nums.begin(),nums.end());

//set 去重
vector<vector<string>> responses;
unordered_set<string> vis;
for(auto& resp:responses){
  for(auto& s:resp){
    if (!vis.insert(s).second) { 
    // second返回的是是否插入成功
    // s 在 vis 中，说明已经出现过了，不需要再统计
      continue;
    }
    //other code
  }
}
```

### `stoi()`, `to_string()`

stoi函数将string转换为int

```cpp
int num = std::stoi(str);
```

to_string函数将int转换为string

```cpp
string str = to_string(num);
```

## 写法优化

### 判断是数字还是字母

`(c >> 6 & 1)`

对于任意小写/大写英文字母字符，其 ASCII 码的二进制都形如 01xxxxxx；
对于任意数字字符，其 ASCII 码的二进制都形如 0011xxxx。

### 0,1->-1,1

`x * 2 - 1`
x == 0 -> -1
x == 1 -> 1
比if-else快

### 大小写转换

```cpp
if (isalpha(s[i])) {
    if (isupper(s[i])) {  // 将大写字母变为小写
        path[i] ^= ' ';  
        // 等同 path[i] = tolower(path[i]);
        dfs(i + 1);
        path[i] ^= ' ';  
        // 等同path[i] = toupper(path[i]);
    } else {
        path[i] ^= ' ';  // 将小写字母变为大写
        dfs(i + 1);
        path[i] ^= ' ';  
    }
}
```

### 将int的每位存到vector中

```cpp
int num = 12345;
vector<int> digit;
for (int base = 10; (num * 10) / base; base *= 10) {
    num.push_back(num % base);
}
```

### 如何打表

[2698.求一个整数的惩罚数](https://leetcode.cn/problems/find-the-punishment-number-of-an-integer/solutions/2497448/gong-shui-san-xie-jian-dan-di-gui-yun-yo-qdxl/?source=vscode)

```cpp
//函数体很短、递归深度≤6，内联可减少一次函数调用开销；大多数编译器会自动决定，但显式标注有助于意图表达。
inline bool check(int t, int x) {
    if (t == x)
        return true;
    int d = 10;
    while (t >= d && t % d <= x) {
        if (check(t / d, x - (t % d)))
            return true;
        d *= 10;
    }
    return false;
}
int f[1010];
int _ = []() {
    for (int i = 1; i < 1010; i++) {
        f[i] = f[i - 1];
        if (check(i * i, i))
            f[i] += i * i;
    }
    return 0;
}();// return 0; lambda 返回值 必须返回点什么来给 _ 赋值；0 占位即可。
/*
`int _ = [](){ ... }();`
静态初始化 - 这行在 main() 之前就会执行。
- 把建表逻辑包装进 lambda，末尾 () 立即调用，返回值赋给哑变量 _。*/
class Solution {
public:
    int punishmentNumber(int n) { return f[n]; }
};
```

| 概念              | 一句话定义                         |
| --------------- | ----------------------------- |
| **打表（预处理）**     | **提前离线算好所有结果，存进数组里，查询时 O(1)** |
| **记忆化搜索（缓存递归）** | **递归/搜索过程中边算边记，避免重复计算**       |

### 计数 || count某一容器内某一元素的数量

```cpp
ranges::count(str,'0);计算str这一字符串中'0'的数量
```

### 得到int的每个数位，得到int的最高数位

```cpp
int num = 12345;
vector<int> digit;
for (int x = num; x; x /= 10) {
    digit.push_back(x % 10);
}
```

```cpp
int num = 12345;
int high = 0;
while(num > 10){
    num /= 10;
    high = num % 10;
}
```

### map中是否有某一键

直接使用mp[key]需谨慎,**如果key不存在,会插入一个默认值**!!!!,太坑了

```cpp
if (mp.count(key)) {
    // 存在
} else {
    // 不存在
}
```

与find的区别

```cpp
unordered_map<string, int> mp = {{"a", 1}, {"b", 2}};
string key = "a";

// 仅判断存在性
if (mp.count(key)) {
    cout << "存在" << endl;
}

// 需要操作元素
auto it = mp.find(key);
if (it != mp.end()) {
    cout << "值为：" << it->second << endl;
    it->second = 3; // 修改值
}

```

### 双向哈希映射

pair 比较是先比较first, 当first相同就比较second(如果不同, 则按照字典序比较, 比如"apple"字典序 < "cherry"字典序)

1. 按照字母出现次数分组

```cpp
/*
给你一个由小写英文字母组成的字符串 s。

对于一个值 k，频率组 是在 s 中恰好出现 k 次的字符集合。

众数频率组 是包含 不同 字符数量最多的频率组。

返回一个字符串，包含众数频率组中的所有字符，字符的顺序 不限 。如果两个或多个频率组的大小并列最大，则选择其频率 k 较大 的那个组。
*/
class Solution {
public:
    string majorityFrequencyGroup(string s) {
        int cnt[26]{};
        for (char b : s) {
            cnt[b - 'a']++;
        }

        unordered_map<int, string> groups;
        int mx = 0;
        for (int i = 0; i < 26; i++) {
            int c = cnt[i];
            if (c == 0) {
                continue;
            }
            groups[c] += 'a' + i;
            if (pair(groups[c].size(), c) > pair(groups[mx].size(), mx)) {
                // 只有当size更大 || size相同,但是字符频率更大
                // 等同于 if(group[c].size() > group[mx].size() || (group[c].size() > group[mx].size() && c > mx))
                mx = c;
            }
        }

        return groups[mx];
    }
};
```

2. 典型的双向哈希映射
```cpp
/*
有 n 个人，每个人都有一个  0 到 n-1 的唯一 id 。

给你数组 watchedVideos  和 friends ，其中 watchedVideos[i]  和 friends[i] 分别表示 id = i 的人观看过的视频列表和他的好友列表。

Level 1 的视频包含所有你好友观看过的视频，level 2 的视频包含所有你好友的好友观看过的视频，以此类推。一般的，Level 为 k 的视频包含所有从你出发，最短距离为 k 的好友观看过的视频。

给定你的 id  和一个 level 值，请你找出所有指定 level 的视频，并将它们按观看频率升序返回。如果有频率相同的视频，请将它们按字母顺序从小到大排列。
*/
class Solution {
public:
    vector<string> watchedVideosByFriends(vector<vector<string>>& watchedVideos, 
                                          vector<vector<int>>& friends, int id, int level) {
        int n = friends.size();
        vector<bool> used(n, false);
        queue<int> q;
        q.push(id);
        used[id] = true;

        // BFS找到距离为level的好友（原代码逻辑正确，保持不变）
        for (int _ = 1; _ <= level; ++_) {
            int span = q.size();
            for (int i = 0; i < span; ++i) {
                int u = q.front();
                q.pop();
                for (int v : friends[u]) {
                    if (!used[v]) {
                        q.push(v);
                        used[v] = true;
                    }
                }
            }
        }

        // 统计视频频次（原代码逻辑正确，保持不变）
        unordered_map<string, int> freq;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const string& watched : watchedVideos[u]) {
                ++freq[watched];
            }
        }

        // 双向哈希映射：用map和set的有序性替代sort
        // map<int, ...> 按频次升序排列；set<string> 按字典序升序排列
        map<int, set<string>> cnt_to_videos;
        for (const auto& [video, cnt] : freq) {
            cnt_to_videos[cnt].insert(video); // 插入set时自动按字典序排序
        }

        // 提取结果：按频次升序遍历map，再按字典序遍历set
        vector<string> ans;
        for (const auto& [cnt, videos_set] : cnt_to_videos) {
            for (const string& video : videos_set) {
                ans.push_back(video);
            }
        }

        return ans;
    }
};

```