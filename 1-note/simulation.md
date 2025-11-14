# 模拟

写模拟注意的是理解题意，抽象出对应的数据结构，对于每个过程如何使用算法或者数据结构模拟

一定边读边写

## 四向移动

在四向移动时，有一种极其优雅的方式。
使用一个方向数组来存储方向，一共四个方向循环，因此可以使用%4的方法来进行循环。

```cpp
class Solution { 
 static constexpr int DIRS[4][2] = {{0, 1}, {1, 0}, {0, -1}, {-1, 0}}; // 右下左上 
public: 
 vector<vector<int>> generateMatrix(int n) { 
  vector ans(n, vector<int>(n)); 
  int i = 0, j = 0, di = 0; 
  for (int val = 1; val <= n * n; val++) { // 要填入的数 
   ans[i][j] = val; 
   int x = i + DIRS[di][0]; 
   int y = j + DIRS[di][1]; // 下一步的位置 // 如果 (x, y) 出界或者已经填入数字 
   if (x < 0 || x >= n || y < 0 || y >= n || ans[x][y]) { 
    di = (di + 1) % 4; // 右转 90° 
   } 
   i += DIRS[di][0]; 
   j += DIRS[di][1]; // 走一步 
  } 
  return ans; 
 } 
}; 
```

对比基础模拟

```cpp
class Solution {
public:
  vector<vector<int>> generateMatrix(int n) {
  vector<vector<int>> ans(n, vector<int>(n, 0));
    enum dire { right = 0, down, left, up };
    dire d = right;
    int count = 1;
    int i = 0, j = 0;
    while (count <= n * n) {
      ans[i][j] = count++;
      switch (d) {
      case right: {
        j++;
        if (j >= n || ans[i][j] != 0) {
          d = down;
          j--;
          i++;
        }
        break;
      }
      case down: {
        i++;
        if (i >= n || ans[i][j] != 0) {
          d = left;
          i--;
          j--;
        }
        break;
      }
      case left: {
        j--;
        if (j < 0 || ans[i][j] != 0) {
          d = up;
          j++;
          i--;
        }
        break;
      }
      case up: {
        i--;
        if (i < 0 || ans[i][j] != 0) {
          d = right;
          i++;
          j++;
        }
        break;
      }
      }
    }
    return ans;
  }
};
```

## 数学过程模拟

31.下一个排列

```plaintext
整数数组的一个 排列  就是将其所有成员以序列或线性顺序排列。

例如，arr = [1,2,3] ，以下这些都可以视作 arr 的排列：[1,2,3]、[1,3,2]、[3,1,2]、[2,3,1] 。
整数数组的 下一个排列 是指其整数的下一个字典序更大的排列。更正式地，如果数组的所有排列根据其字典顺序从小到大排列在一个容器中，那么数组的 下一个排列 就是在这个有序容器中排在它后面的那个排列。如果不存在下一个更大的排列，那么这个数组必须重排为字典序最小的排列（即，其元素按升序排列）。

例如，arr = [1,2,3] 的下一个排列是 [1,3,2] 。
类似地，arr = [2,3,1] 的下一个排列是 [3,1,2] 。
而 arr = [3,2,1] 的下一个排列是 [1,2,3] ，因为 [3,2,1] 不存在一个字典序更大的排列。
给你一个整数数组 nums ，找出 nums 的下一个排列。
```

神人思路:[数学过程模拟](https://leetcode.cn/problems/closest-equal-element-queries/solutions/3613906/er-fen-cha-zhao-jian-ji-xie-fa-pythonjav-516v/?source=vscode)
