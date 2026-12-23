//
// Created by jason on 2026/12/23.
//
#include<iostream>
#include<unordered_set>
#include<unordered_map>

using namespace std;
/*
无序关联式容器
unordered_set : 存储内容key，不允许重复key
unordered_multiset ： 存储内容key，允许重复key
unordered_map ： 存储内容key-value，和map一样是pair对象，不允许重复key
unordered_multimap ： 存储内容key-value，和multimap一样是pair对象，允许重复key

底层实现为哈希表
*/


int main() {
    /*
    unordered_set ： 用于存储不重复的内容，不保证顺序
    */
    //初始化
    unordered_set<int> s1;
    unordered_set<int> s2 = {1,2,3,5,4};
    unordered_set<int> s3(s2);
    unordered_set<int> s4(s2.begin(),s2.end());

    //插入insert（）
    //s4 = {1,2,3,5,4};
    s4.insert(6); // return pair<iterator, bool> iterator:插入元素迭代器
    s4.insert(12);
    //emplace（）直接构造

    //查找find()
    auto it1 = s4.find(2); //return iterator
    cout<<*it1<<endl;
    //count() 元素数量 return 0 or 1
    //contains() 元素是否存在

    //删除 erase()

    //遍历
    for (auto it = s4.begin(); it != s4.end(); ++it) {
        cout << *it << " ";
    }cout<<endl;

    for (const auto& x : s4) {
        cout << x << " ";
    }cout<<endl;

    /*
    unordered_multiset ： 用于存储可重复的内容，不保证顺序
    */
    //insert() return iterator
    //erase() 删除所有指定对象
    //equal_range() 用于获取所有与指定键相等的元素所在的区间。

    /*
    unordered_map ： 它用于建立键与值之间的映射关系。键不可重复
    */
    unordered_map<int,string> mp;
    unordered_map<int,string> mp1 = {
        {1,"zs"},
        {2,"ls"},
        {3,"ww"}
    }; //存储类型 pair<const int,string>

    //插入 insert() return pair<iterator, bool>
    auto it2 = mp1.insert({4,"ll"});
    if (it2.second) {
        cout<<"这是一个新键，插入成功";
    }else {
        cout<<"键已存在，插入失败";
    }cout<<endl;

    mp1[1] = "zs_revised";
    cout<<mp1[1]<<endl;

    //insert_or_assign() 键不存在，插入元素。 键已存在，修改对应的值。
    //try_emplace() 如果键已经存在，则不会在容器内部构造新的映射值对象。

    /*
    元素访问  [] 当访问mp1[100];时，若不存在这个键，则会自动初始化这个对象，并赋默认值
            at() 不存在键时会抛出异常，而不自动初始化
            find() 查找指定键，返回iterator 不存在键时返回end()
    */

    /*
    元素修改 [] return value& 可直接修改
            迭代器修改 auto it = mp1.find(1);if(it!=mp.end()){it->second = "xx"};
    */

    /*
    元素删除 erase() 指定键 ； 迭代器 ； 迭代器区间
    清空    clear()
    */

    /*
    unordered_multimap : 存储pair<const key , value>类型的键值对，允许重复键
    */
    unordered_multimap<string, string> multi_mp;

    multi_mp.insert({"研发部", "张三"});
    multi_mp.insert({"研发部", "李四"});
    multi_mp.insert({"研发部", "王五"});
    multi_mp.insert({"销售部", "赵六"});

    //count() 统计键数量
    cout<<multi_mp.count("研发部")<<endl;

    //equal_range() 获取指定键区间，返回值pair<
    auto [first , last] = multi_mp.equal_range("研发部");
    for (auto it = first; it != last; ++it) {
        cout << it->second << endl;
    }

    //删除 erase() 会删除所有传入键的对象，可以指定迭代器删除

    //桶与负载因子
    //bucket_count() return 当前哈希表中桶的数量。
    //bucket() 获取指定键的桶编号
    //bucket_size（）获取指定桶内的元素数量

    return 0;
}