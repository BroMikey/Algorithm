# sort

## 计数排序

用于值域较小的排序需求。

### 算法思想

计数排序的算法思想是：
直接将每个元素的出现次数统计出来，然后根据出现次数将元素放到正确的位置上。

[1297.子串的最大出现次数]

能想出来这种排序的真是神人也。

```cpp
class Solution {
public:
  vector<int> getSubarrayBeauty(vector<int> &nums, int k, int x) {
    int n = nums.size();
    vector<int> ans(n - k + 1);

    int BIAS = 50;
    vector<int> cnt(BIAS * 2 + 1);

    for (int i = 0; i < n; i++) {
      cnt[nums[i] + BIAS]++; // 移入窗口的元素
      if (i < k - 1)
        continue;
      int left = x;
      for (int j = 0; j < BIAS; j++) { // 找到第x小的元素，更新答案
        left -= cnt[j];
        if (left <= 0) {
          ans[i - k + 1] = j - BIAS;
          break;
        }
      }
      cnt[nums[i - k + 1] + BIAS]--; // 移出窗口的元素
    }
    return ans;
  }
};
```
