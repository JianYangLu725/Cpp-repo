//
// Created by jason on 2026/12/19.
//
#include<iostream>
#include<deque>

using namespace std;

void print(const deque<int>& dq) {
    for (auto it = dq.begin(); it != dq.end(); ++it) {
        cout << *it << " ";
    }cout<<endl;
}

/*
 双端队列 deque 指针数组，每个元素是一个指向一个缓冲区数组的指针，缓冲区大小动态变化
 支持头插头删，尾插尾删
 */
int main() {
    /*
     deque的创建
     */
    deque<int> dq(5,10);

    /*
     访问
     dq[]
     dq.at()
     dq.front()
     dq.back()
     返回引用，可修改
     */

    /*
    插入与删除
     */
    //插入
    //头尾插入会导致迭代器失效，即使迭代器对应元素的内存地址没有变也有可能迭代器失效
    dq.push_front(1);
    dq.push_back(2);
    print(dq);

    //删除
    dq.pop_front();
    dq.pop_back();//没有返回值，不能对空容器执行删除操作
    print(dq);

    //指定位置插入 insert
    dq.insert(dq.begin(),1);
    dq.insert(dq.end(),2);
    dq.insert(dq.begin(),3,100);//在指定位置前一个元素插入
    print(dq);

    //指定位置删除 erase
    dq.erase(dq.begin(),dq.begin()+3);//范围
    print(dq);

    //清空 dq.clear()

    /*
     容量
     size（）
     resize（）
     empty（）
     shrink_to_fit（）
     注意：deque没有reserve（）和capacity（）和data（）
     */

    /*
     遍历
     */
    //下标遍历
    for (int i = 0; i < dq.size(); i++) {
        cout<<dq[i]<<" ";
    }cout<<endl;

    //迭代器遍历
    for (auto it = dq.begin(); it != dq.end(); it++) {
        cout<<*it<<" ";
    }cout<<endl;

    //范围for
    for (const auto& i : dq) {
        cout<<i<<" ";
    }cout<<endl;

    //emplace_front(val) emplace_back(val) emplace(pos,val)
    //emplace直接在对应位置调用存储类的构造函数构造对象
    //push_back push_front insert 是将对已有对象拷贝或移动到头部
    return 0;
}