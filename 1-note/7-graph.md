# 图

## 图的表示

[图](https://www.hello-algo.com/chapter_graph/graph/#2)

### 邻接矩阵

设图的顶点数量为，邻接矩阵（adjacency matrix）使用一个大小 n * n 的矩阵来表示图，每一行（列）代表一个顶点，矩阵元素代表边，或表示两个顶点之间是否存在边。

邻接矩阵具有以下特性。

- 在简单图中，顶点不能与自身相连，此时邻接矩阵主对角线元素没有意义。
- 对于无向图，两个方向的边等价，此时邻接矩阵关于主对角线对称。
- 将邻接矩阵的元素从 0 和 1 替换为权重，则**可表示有权图**。

使用邻接矩阵表示图时，我们可以直接访问矩阵元素以获取边，因此增删查改操作的效率很高，时间复杂度均为O(1)。然而，矩阵的空间复杂度为O(n^2)，内存占用较多。

### 邻接表

邻接表（adjacency list）n 个链表来表示图，链表节点表示顶点。第i个链表对应顶点i ，其中存储了该顶点的所有邻接顶点（与该顶点相连的顶点）。图 9-6 展示了一个使用邻接表存储的图的示例。

邻接表仅存储实际存在的边，而边的总数通常远小于 n ^ 2 ，因此它更加节省空间。然而，在邻接表中需要通过遍历链表来查找边，因此其时间效率不如邻接矩阵。

观察图 9-6 ，邻接表结构与哈希表中的“链式地址”非常相似，因此我们也可以采用类似的方法来优化效率。比如当链表较长时，可以将链表转化为 AVL 树或红黑树，从而将时间效率从O(n)优化至O(log n) ；还可以把链表转换为哈希表，从而将时间复杂度降至O(1)。

## 图的操作

### 创建图

#### 基于邻接矩阵

#### 基于邻接表

### 添加，删除边

- 基于邻接矩阵

```cpp

```

- 基于邻接表

```cpp

```

### 遍历图

#### 基于邻接矩阵

```cpp

```

#### 基于邻接表

- dfs

    ```cpp
    vector<int> solve(int n, vector<vector<int>>& edges) {
        // 节点编号从 0 到 n-1
        vector<vector<int>> g(n);
        for (auto& e : edges) {
            int x = e[0], y = e[1];
            g[x].push_back(y);
            g[y].push_back(x); // 无向图
        }

        vector<int8_t> vis(n);

        auto dfs = [&](this auto&& dfs, int x) -> int {
            vis[x] = true; // 避免重复访问节点
            int size = 1;
            for (int y : g[x]) {
                if (!vis[y]) {
                    size += dfs(y);
                }
            }
            return size;
        };

        // 计算每个连通块的大小
        vector<int> ans;
        for (int i = 0; i < n; i++) {
            if (!vis[i]) { // i 没有访问过
                int size = dfs(i);
                ans.push_back(size);
            }
        }
        return ans;
    }
    ```

- bfs: 对于需要多次遍历图, 且每次遍历独立的情况, 可以将via访问过的点标记为起点
    bfs遍历有两个应用, 1是层序遍历, 要求一层层的遍历, 每遍历一层就修改一次变量(如步数), 2是bfs遍历, 直接bfs,求出单源最短路
    ```cpp
        // 计算从 start 到各个节点的最短路长度
    // 如果节点不可达，则最短路长度为 -1
    // 节点编号从 0 到 n-1，边权均为 1
    vector<int> bfs(int n, vector<vector<int>>& edges, int start) {
        vector<vector<int>> g(n);
        for (auto& e : edges) {
            int x = e[0], y = e[1];
            g[x].push_back(y);
            g[y].push_back(x); // 无向图
        }

        vector<int> dis(n, -1); // -1 表示尚未访问到
        queue<int> q;
        dis[start] = 0;
        q.push(start);
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int y : g[x]) {
                if (dis[y] < 0) {
                    dis[y] = dis[x] + 1;
                    q.push(y);
                }
            }
        }
        return dis;
    }
    ```

## 最短路

### djkstra

```cpp
// 返回从起点 start 到每个点的最短路长度 dis，如果节点 x 不可达，则 dis[x] = LLONG_MAX
// 要求：没有负数边权
// 时间复杂度 O(n + mlogm)，注意堆中有 O(m) 个元素
vector<long long> shortestPathDijkstra(int n, vector<vector<int>>& edges, int start) {
    // 注：如果节点编号从 1 开始（而不是从 0 开始），可以把 n 加一
    vector<vector<pair<int, int>>> g(n); // 邻接表
    for (auto& e : edges) {
        int x = e[0], y = e[1], wt = e[2];
        g[x].emplace_back(y, wt);
        // g[y].emplace_back(x, wt); // 无向图加上这行
    }

    vector<long long> dis(n, LLONG_MAX);
    // 堆中保存 (起点到节点 x 的最短路长度，节点 x)
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> pq;
    dis[start] = 0; // 起点到自己的距离是 0
    pq.emplace(0, start);

    while (!pq.empty()) {
        auto [dis_x, x] = pq.top();
        pq.pop();
        if (dis_x > dis[x]) { // x 之前出堆过
            continue;
        }
        for (auto& [y, wt] : g[x]) {
            auto new_dis_y = dis_x + wt;
            if (new_dis_y < dis[y]) {
                dis[y] = new_dis_y; // 更新 x 的邻居的最短路
                // 懒更新堆：只插入数据，不更新堆中数据
                // 相同节点可能有多个不同的 new_dis_y，除了最小的 new_dis_y，其余值都会触发上面的 continue
                pq.emplace(new_dis_y, y);
            }
        }
    }

    return dis;
}
```

### floyd

本质是三维dp

```cpp
// 返回一个二维列表，其中 (i,j) 这一项表示从 i 到 j 的最短路长度
// 如果无法从 i 到 j，则最短路长度为 LLONG_MAX / 2
// 允许负数边权
// 如果计算完毕后，存在 i，使得从 i 到 i 的最短路长度小于 0，说明图中有负环
// 节点编号从 0 到 n-1
// 时间复杂度 O(n^3 + m)，其中 m 是 edges 的长度
vector<vector<long long>> shortestPathFloyd(int n, vector<vector<int>>& edges) {
    const long long INF = LLONG_MAX / 2; // 防止加法溢出
    vector f(n, vector<long long>(n, INF));
    for (int i = 0; i < n; i++) {
        f[i][i] = 0;
    }

    for (auto& e : edges) {
        int x = e[0], y = e[1];
        long long wt = e[2];
        f[x][y] = min(f[x][y], wt); // 如果有重边，取边权最小值
        f[y][x] = min(f[y][x], wt); // 无向图
    }

    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++) {
            if (f[i][k] == INF) { // 针对稀疏图的优化
                continue;
            }
            for (int j = 0; j < n; j++) {
                f[i][j] = min(f[i][j], f[i][k] + f[k][j]);
            }
        }
    }
    return f;
}

```

