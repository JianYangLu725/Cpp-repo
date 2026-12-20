//
// Created by jason on 2026/12/20.
//
#include<iostream>
#include<list>
#include<iterator>
#include<algorithm>

using namespace std;

/*
list : 双向循环链表
维护一个哨兵节点 （虚拟节点）与头节点互相指向，形成循环链表
每个节点维护next 指向下一个节点的地址
          prev 指向前一个节点的地址
          val 当前节点值
*/

void print(const list<int>& lst) {
    for (auto it = lst.begin(); it != lst.end(); it++) {
        cout << *it << " ";
    }cout<<endl;
}
int main() {
    /*
    list 初始化
    */
    list<int> lst;
    lst.push_front(1); //1
    lst.push_front(2); //2 1
    lst.push_back(3); //2 1 3
    lst.push_back(4); //2 1 3 4
    print(lst);

    list<int> l1;                // 空链表

    list<int> l2(5);             // 5个0

    list<int> l3(5, 100);        // 5个100

    list<int> l4{10, 20, 30};    // 列表初始化

    list<int> l5(l4);            // 拷贝构造

    list<int> l6(l4.begin(), l4.end()); // 区间构造

    //可以使用其他容器的区间来构造
    vector<int> v = {1,2,3,4,5,6};
    list<int> l_v(v.begin(), v.end());
    print(l_v);

    /*
     list 赋值
     =
     assign(n,val) assign(it_begin,it_end)
     */

    /*
    list 容量相关
    empty()
    size()
    resize() resize(n,val)
    clear()
    max_size()
    无capacity()
    */

    /*
    list 元素访问 与 迭代器
    */
    //lst = {2,1,3,4}
    cout<<lst.front()<<" "<<lst.back()<<endl;//返回元素引用，空链表不能调用
    //list[i]; err:list不支持随机访问，其属于非连续存储

    //迭代器:list提供双向迭代器
    auto it = lst.begin();
    cout<<*it<<endl;
    it++;
    cout<<*it<<endl;
    it--;
    cout<<*it<<endl;
    //cout<<*(it+1)<<endl; list不支持
    //通过引入头文件<iterator> 使用advance（）可以访问指定位置元素，直接改变传入迭代器
    advance(it,1); //返回值空，但传入的是迭代器引用，类似于执行it+1
    cout<<*it<<endl;
    //next() 返回移动后的迭代器，不改变传入迭代器
    //prev（） 返回移动后的迭代器，不改变传入迭代器

    /*
    list 增删改查
    支持头插 尾插 头删 尾删 push_front() push_back() pop_front() pop_back() 均为空返回值
    指定位置插入 insert(it_pos,val) it_pos:迭代器
    指定位置删除 erase(it_pos)
    指定区间删除 erase(it_begin_pos,it_end_pos) it_begin_pos:迭代器开始位置 it_end_pos：迭代器结束位置 左闭右开
    删除指定所有值 remove(val)
    */
    //查找 list无查找接口，需要用到算法库<algorithm>
    auto it_find = find(lst.begin(), lst.end(),3);
    if (it_find != lst.end()) {
        cout << "找到了：" << *it_find << endl;
    }

    /*
    删除元素使当前元素迭代器失效
    erase()返回删除元素迭代器位置的下一个元素迭代器
    */
    auto it_find_next = lst.erase(it_find);
    cout<<*it_find_next<<endl; // 4

    /*
    一些算法：
    remove(val);
    remove_if();
    sort();
    reverse();反转链表
    unique();相邻元素去重，保留第一个元素
    splice();节点转移,传入接受节点的链表位置，以及另一个链表节点转移位置
    merge();合并两个有序链表
    */

    return 0;
}