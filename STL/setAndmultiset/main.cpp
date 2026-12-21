//
// Created by jason on 2026/12/21.
//
#include<iostream>
#include<set>

using namespace std;

/*
set 使用红黑树对无序数组排序，默认升序，删除重复值
multiset 允许重复值
*/
template<class T>
void print(const set<T>& s)   {
    for (auto it = s.begin(); it != s.end(); ++it) {
        cout << *it << " ";
    }cout<<endl;
}
int main() {
    /*
    构造
    */
    set<int> s;
    s = {4, 2, 6, 1, 2};

    //拷贝构造
    set<int> s1(s);
    set<int> s2 = s;

    //使用其他容器初始化
    vector<int> v = {4, 2, 6, 1, 2};
    set<int> s3(v.begin(),v.end());

    //降序构造
    set<int,greater<int>> s4(v.begin(),v.end());

    /*
    插入 insert() 返回pair<iterator, bool> pair.first : 	指向新插入元素或已有等价元素的迭代器
                                          pair.second : 是否插入成功
    */
    auto res = s.insert(3);
    cout<<*res.first<<endl; // 3

    /*
    删除 erase() 返回删除元素的数量,传迭代器返回删除位置的下一个元素的迭代器
    清空 clear()
    */

    /*
     查找
     find() 查找指定元素
     count() 统计指定元素出现次数
     contains() 判断元素是否存在 C++20
     lower_bound(x) 默认升序下，第一个大于等于x的元素
     upper_bound(x) 默认升序下，第一个大于x的元素
    */

    /*
    set的双向迭代器
    */
    //s = 1 2 3 4 5 6
    auto it = s.begin();

    cout << *it << endl;  // 1

    ++it;

    cout << *it << endl;  // 2

    --it;

    cout << *it << endl;  // 1

    //不支持随机访问 因为其存储空间非连续
    //err : s[0]; or it+1; or s.end()-1;
    //使用next（）移动迭代器
    auto it2 = next(s.begin(),2);
    cout << *it2 << endl; // 3

    /*
    自定义排序规则
    注意，set是严格有序，而priority_queue不是严格有序，只保证父节点与子节点的顺序
    //1 对于自定义类型T，可以在类内重载其比较符
    //2 对于自定义类型T，可以自定义仿函数myCompare，实现bool operator()(const T& a,const T& b){}参考priority_queue
    */

    //multiset 类似set
    return 0;
}