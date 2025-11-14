#pragma once
#include <bits/stdc++.h>
using namespace std;

// ================== 开关控制 ==================
#ifdef DEBUG   // 本地调试模式（编译时加 -DDEBUG）
    #define DEBUG_MODE 1
#else
    #define DEBUG_MODE 0
#endif

// ================== 判断容器类型 ==================
template <typename T, typename _ = void>
struct is_container : false_type {};

template <typename... Ts>
struct is_container_helper {};

template <typename T>
struct is_container<
    T,
    conditional_t<
        false,
        is_container_helper<
            typename T::value_type,
            decltype(declval<T>().begin()),
            decltype(declval<T>().end())
        >,
        void
    >
> : true_type {};

// ================== 打印逻辑 ==================
// 普通元素
template <typename T>
enable_if_t<!is_container<T>::value, void>
print_any(const T& x) {
    cerr << x;
}

// pair 特化
template <typename T1, typename T2>
void print_any(const pair<T1, T2>& p) {
    cerr << "(";
    print_any(p.first);
    cerr << ", ";
    print_any(p.second);
    cerr << ")";
}

// 容器递归展开
template <typename T>
enable_if_t<is_container<T>::value, void>
print_any(const T& container) {
    cerr << "[ ";
    for (auto& elem : container) {
        print_any(elem);
        cerr << " ";
    }
    cerr << "]";
}

// 包装函数（带名字）
template <typename T>
void printContainer(const T& container, string name = "") {
    if constexpr (DEBUG_MODE) {
        if (!name.empty()) cerr << name << " = ";
        print_any(container);
        cerr << "\n";
    }
}

// ================== 基本调试宏 ==================
#if DEBUG_MODE
    #define debug(x) cerr << #x << " = ", print_any(x), cerr << "\n"
    #define debug2(x,y) cerr << #x << " = ", print_any(x), cerr << ", " << #y << " = ", print_any(y), cerr << "\n"
    #define debug3(x,y,z) cerr << #x << " = ", print_any(x), cerr << ", " << #y << " = ", print_any(y), cerr << ", " << #z << " = ", print_any(z), cerr << "\n"
#else
    #define debug(x)
    #define debug2(x,y)
    #define debug3(x,y,z)
#endif

// ================== 可变参数调试 ==================
#if DEBUG_MODE
    #define debug_all(...) cerr << "[" << #__VA_ARGS__ << "] = ", debug_out(__VA_ARGS__)
    void debug_out() { cerr << endl; }
    template <typename Head, typename... Tail>
    void debug_out(Head H, Tail... T) {
        print_any(H);
        if (sizeof...(T)) cerr << ", ";
        debug_out(T...);
    }
#else
    #define debug_all(...)
#endif

