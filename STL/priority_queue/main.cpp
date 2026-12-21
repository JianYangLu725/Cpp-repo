//
// Created by jason on 2026/12/21.
//
#include<iostream>
#include<vector>
#include<functional>
#include<queue>

using namespace std;

/*
priority_queue 优先队列 ：优先级高的元素先出队，默认使用vector<T>实现，priority_queue是一种容器适配器，和stack和queue一样不提供迭代器
                        默认大根堆 数据结构表现为完全二叉树并且父节点比孩子节点要大——priority_queue<T , vector<T> , less<T>>
*/
//遍历方法，拷贝后通过不断出队遍历
template<class T>
void print(priority_queue<T> pq) {
    while (!pq.empty()) {
        cout << pq.top() << " ";
        pq.pop();
    }
}
int main() {
    /*
     构造
     */
    int arr[] = {30, 10, 50, 20, 40};
    priority_queue<int> pq(arr,arr+5);
    print(pq);

    //迭代器构造
    vector<int> v = {31, 11, 51, 21, 41};

    priority_queue<int> pq1(v.begin(), v.end());

    //拷贝构造
    priority_queue<int> pq2(pq);

    /*
    常用接口
    | 成员函数 | 功能 | 时间复杂度（默认底层容器） |
    |---|---|---|
    | `push(val)` | 插入元素 | 均摊 O(log n) |
    | `emplace(args...)` | 原地构造元素并调整堆 | 均摊 O(log n) |
    | `pop()` | 删除堆顶元素 | O(log n) | 返回void
    | `top()` | 访问堆顶元素 | O(1) | 返回const_reference,不能通过返回值修改
    | `empty()` | 判断是否为空 | O(1) |
    | `size()` | 获取元素数量 | O(1) |
    | `swap()` | 交换两个优先队列 | 通常 O(1) |
    */

    /*
    自定义排序接口
    priority_queue<T , vector<T> , Compare> Compare这个类可自行实现
    如
    struct task{
        int id;
        int priority;
    }
    struct taskCompare{
        bool operator()(const task& a , const task& b) const {
            return a.priority < b.priority; // 优先执行对象b
        }
    }
    传建时 ： priority_queue<task , vector<task> , taskCompare> pq;
    */

    /*
    STL中的堆算法
    引入头文件 <algorithm>
    | 函数 | 功能 | 时间复杂度 |
    |---|---|---|
    | `make_heap()` | 将已有数据构建成堆 | O(n) |
    | `push_heap()` | 对新加入的末尾元素进行堆调整 | O(log n) |
    | `pop_heap()` | 将堆顶移动至末尾并调整剩余区间 | O(log n) |
    | `sort_heap()` | 堆排序 | O(n log n) |
    | `is_heap()` | 判断是否满足堆性质 | O(n) |
    */
    return 0;
}