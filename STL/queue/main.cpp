//
// Created by jason on 2026/12/20.
//
#include<iostream>
#include<queue>

using namespace std;

/*
queue 是一种遵循先进先出（FIFO，First In First Out）原则的数据结构。
和stack一样是容器适配器，默认使用deque实现
*/

int main() {
    //构造与初始化
    queue<int> q1;
    q1.push(1);
    q1.push(2);
    queue<int> q2(q1);//拷贝构造 q1 q2 各自管理自己的内存空间

    /*
    | 成员函数 | 功能 | 返回值 | 默认时间复杂度 |
    |---····· |---   |---   |---            |
    | push(val) | 队尾插入元素 | void | O(1) |
    | pop() | 删除队头元素 | void | O(1) |
    | front() | 获取队头元素 | 元素引用 | O(1) |
    | back() | 获取队尾元素 | 元素引用 | O(1) |
    | empty() | 判断是否为空 | bool | O(1) |
    | size() | 获取元素数量 | size_type | O(1) |
    | emplace(...) | 队尾原地构造元素 | C++17 起返回底层构造结果 | O(1) |
    | swap() | 交换两个队列 | void | O(1) |
     */


    return 0;
}