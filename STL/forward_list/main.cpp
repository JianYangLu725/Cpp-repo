//
// Created by jason on 2026/12/23.
//
#include<iostream>
#include<forward_list>

using namespace std;

/*
forward_list : 单向链表，list双向链表，其每个节点维护prev和next指针，而forward_list只维护next指针
*/
//使用forward_list删除所有偶数
template<class T>
forward_list<T> eraseEven(forward_list<T>& l) {
    auto prev = l.before_begin();
    auto cur = prev++;

    while (cur != l.end()) {
        if (*cur % 2 == 0) {
            cur = l.erase_after(prev);
        }else {
            prev = cur;
            cur++;
        }
    }
    return l;
}
int main() {
    //初始化
    forward_list<int> l1;
    forward_list<int> l2(5);
    forward_list<int> l3(5, 10);
    forward_list<int> l4{10, 20, 30};
    forward_list<int> l5(l4);

    //元素访问 只提供front（）访问头部元素,不支持随机访问，l[i],l.at(i),l.back()均产生未定义行为
    cout<<l2.front()<<endl;

    forward_list<int> l{10, 20, 30};
    //头插 头删 push_front() pop_front()

    //插入 ！！！ insert_after() 在迭代器指向的后面一个位置插入元素
    //因为forward_list没有维护前驱节点，
    auto it = l.begin();
    l.insert_after(it,1);
    //使用before_begin（）获取begin()前的迭代器（虚拟头节点），完成头插
    auto virtualHead = l.before_begin();
    l.insert_after(virtualHead,2);
    cout<<l.front()<<endl;


    //remove() 删除所有指定值的元素 O(n)
    //remove_if() 删除满足条件的指定元素 O(n)
    //reverse() 反转链表 O(n)
    //sort() 排序，forward_list独立实现
    //unique() 删除连续重复元素。 O(n)
    //merge() 合并两个按照相同规则排好序的链表。 O(n+m)
    //splice_after() 将另一个链表的节点转移到指定位置之后。 O(m)

    return 0;
}