# tree

## 写法技巧

### 判断是否为叶子节点

```cpp
if(node->left==node->right)
```

### 是否回溯的判断|恢复现场

如果归的过程时,如果使用到了递归树的子树的结果,那么需要回溯,否则不需要回溯.

## 递归树

因为递归树用的实在太多了,得提前刷 刷题

- 递就是先序遍历，遍历一个点更新在此点上情况，并维护全局的情况；

- 归就是后序遍历，根据左子树的情况和右子树的情况，得到本树的情况。

- 一个是把每个点的情况都计算一遍维护最值，一个是根据左子树整体情况和右子树整体情况得到当前树的整体情况。

- 递很像回溯算法，归很像动态规划算法。

### 提前返回的条件

- 树为空
- 树当前遍历到的节点为空
- 树的节点的值等于目标值

- 最优性剪枝

```cpp
int findSecondMinimumValue(TreeNode* root) {
    int ans = -1;
    int rootval = root->val;
    function<void(TreeNode*)> dfs = [&](TreeNode* node) -> void {
        // 找到第二小的数,根最小,因此只需要遍历找到第二小的数字
        // 也就是当ans==-1时,遇到的大于rootval的第一个值
        //  1
        // 3     1
        // 3 4   1 2
        if (node == nullptr) return;
        if (ans != -1 && node->val >= ans) {
            // 当ans!=-1时,说明在前面的遍历过程中已经找到了大于rootval的节点
            // ans!=-1时,后遍历到的值>=ans便说明遍历的当前子树最小值已经比ans大了,不可能是第二小的值
            return;
        }
        if (node->val > rootval) {
            // 这里不需要判断后来遍历到的值是否比之前遍历到的值小,因为>=ans的都已经提前返回了
            ans = node->val;
        }
        dfs(node->left);
        dfs(node->right);
    };
    dfs(root);
    return ans;
}
```

### 自顶而下的递归

在[递]的过程中计算

思考过程:

- 处理边界条件
- 处理当前节点
- 递归处理左子树
- 递归处理右子树

```cpp
class Solution {
public:
    TreeNode* addOneRow(TreeNode* root, int val, int depth) {
        function<void(TreeNode*, int)> dfs = [&](TreeNode* node,
                                                 int dep) -> void {
            if (node == nullptr) {
                return;
            }
            if (dep == depth - 1) {
                TreeNode *a = new TreeNode(val), *b = new TreeNode(val);
                a->left = node->left, b->right = node->right;
                node->left = a, node->right = b;
            } else {
                dfs(node->left, dep + 1);
                dfs(node->right, dep + 1);
            }
        };
        if (depth == 1) {
            return new TreeNode(val, root, nullptr);
        }
        dfs(root, 1);
        return root;
    }
};
```

### 自底而上的递归

在[归]的过程中计算
思考过程

- 处理边界条件
- 递归处理左子树
- 递归处理右子树
- 处理当前节点

模板

```cpp
bool evaluateTree(TreeNode* root) {
    // 边界条件
    if (!root->left && !root->right) {
        return root->val == 1;
    }
    // 递归处理左子树
    bool left = evaluateTree(root->left);
    // 递归处理右子树
    bool right = evaluateTree(root->right);
    // 处理当前节点
    return root->val == 2 ? left | right : left & right;
}
```

```cpp
class Solution {
public:
    TreeNode* addOneRow(TreeNode* root, int val, int depth) {
        // 边界条件
        if (depth == 1) {
            return new TreeNode(val, root, nullptr);
        }
        if (root == nullptr)
            return root;
        if (depth == 2) {
            root->left = new TreeNode(val, root->left, nullptr);
            root->right = new TreeNode(val, nullptr, root->right);
            return root;
        }
        // 递归处理左子树
        root->left = addOneRow(root->left, val, depth - 1);
        // 递归处理右子树
        root->right = addOneRow(root->right, val, depth - 1);
        // 处理当前节点
        return root;
    }
};
```

## 二叉树中的深度

树的深度为根节点到最远叶子节点的最长路径上的节点数。(根节点的深度为1)

深度的求解方式

```cpp
ans = max(l_dep, r_dep);
return max(l_dep, r_dep) + 1;
```

两种方式求深度

```cpp
class Solution {
public:
    int maxDepth(TreeNode* root) {
        if (root == nullptr) return 0;
        return max(maxDepth(root->left), maxDepth(root->right)) + 1;
    }
    int maxDepth2(TreeNode* root){
        int ans = 0;
        function<int(TreeNode*)> dfs = [&](TreeNode* node)->int{
            if(node==nullptr){
                return 0;
            }
            int l_dep = dfs(node->left);
            int r_dep = dfs(node->right);
            ans = max(l_dep, r_dep)+1;
            return max(l_dep,r_dep)+1;
        };
        dfs(root);
        return ans;
    }
};

```

妙用size

```cpp
class Solution {
public:
vector<int> rightSideView(TreeNode* root) {
    vector<int> ans;
    function<void(TreeNode*,int)> dfs = [&](TreeNode* node, int cnt)->void{
        if(!node)return;
        if(cnt==ans.size()){
            // 如果当前深度等于ans的size,说明当前深度的节点还没有被遍历到
            // 每次遍历到一个深度,都会将ans的size+1,因此size可以作为当前深度的标志
            // 同时传入参数代表dfs的深度,因此cnt==ans.size()表示当前深度的节点还没有被遍历到
            ans.push_back(node->val);
        }
        dfs(node->right,cnt+1);
        dfs(node->left,cnt+1);
    };   
    dfs(root,0);
    return ans;
}
};
```

与此同时还有层序遍历中queue的size,可以用来辅助遍历每一层的节点
层序遍历求解方法

```cpp
class Solution {
public:
  vector<int> rightSideView(TreeNode* root) {
    vector<int> ans;
    queue<TreeNode*> q;
    if(root)
      q.push(root);
    while(!q.empty()){
      int size = q.size();
      for(int i=0;i<size;i++){
        TreeNode* node = q.front();
        q.pop();
        if(i==size-1){
          ans.push_back(node->val);
        }
        if(node->left)
          q.push(node->left);
        if(node->right)
          q.push(node->right);
      }
    }
    return ans;
  }
}
```

## 二叉树的直径

直径的定义是二叉树中任意两个节点路径长度中的最大值。

直径的求解方法

```cpp
ans = max(ans, l + r);
return max(l, r) + 1;
```

```cpp
class Solution {
public:
  int diameterOfBinaryTree(TreeNode* root) {
    int ans = 0;
    function<int(TreeNode*)> dfs = [&](TreeNode* node) -> int {
      if (node == nullptr) return 0;
      int l = dfs(node->left);
      int r = dfs(node->right);
      ans = max(ans, l + r);
      // 最重要的是ans的更新方式
      // 深度的更新是ans = max(l, r)+1
      // 直径的更新是ans = max(ans,l + r);
      return max(l, r) + 1;
    };
    dfs(root);
    return ans;
  }
};
```
