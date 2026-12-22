//
// Created by jason on 2026/12/22.
//
#include<iostream>
#include<map>

using namespace std;

/*
map : 是一种有序关联式容器，默认升序，通过键排序，存储数据类型为pair类模版，具体为键值对形式——pair<key,value>,初始化map时指定key，value类型
      通过键访问元素，map不允许重复键存在，multimap允许重复键存在
*/

/*
pair : 是一种可以将两种数据组合在一起的类模版，这两个数据可以有不同的类型
       简单理解为 ：
        template<typename T1, typename T2>
        struct pair {
            T1 first;
            T2 second;
        };

        通过以下方法创建
        pair<int, string> p1(1, "张三");

        pair<int, string> p2{2, "李四"};

        pair<int, string> p3 = make_pair(3, "王五");

        auto p4 = make_pair(4, string("赵六"));
*/

int main() {
    /*
    初始化
    */
    map<int,string> m1;

    //初始化列表
    map<int, string> m2{
        {3, "王五"},
        {1, "张三"},
        {2, "李四"}
    };

    //拷贝构造
    map<int , string> m3(m2);

    //区间构造 -- 迭代器
    //指定降序构造
    map<int , string , greater<int>> m4{
        {3,"ww"},
        {1,"zs"},
        {2,"ls"}
    };

    /*
    增删改查
    */
    //插入 insert()
    map<int , string> m;
    auto it =m.insert({1,"jason1"});//直接初始化pair对象，存入容器，返回pair<iterator,bool>. iterator : 插入位置迭代器 bool : 插入是否成功
    cout<<it.first->second<<endl; // 输出存储对象 pair<key , value>中的value “jason”

    //[]重载插入
    m[3] = "jason3";
    cout<<m[3]<<endl;
    //operator[]底层 : 指向[]时，会查看该位置是否存在key，不存在则初始化，这回导致size+1,注意返回值是value引用

    //emplace()
    m.emplace(2,"jason2");//直接传递参数给构造函数，直接构造键值对

    //查找
    //find() 返回第一个匹配键的迭代器
    //lower_bound()	第一个 Key ≥ k 的元素迭代器
    //upper_bound()	第一个 Key > k 的元素的迭代器
    //查找成功 返回该pair类型元素处的迭代器
    //查找失败 返回end()
    auto it2 = m.find(1);
    cout<<it2->second<<endl;

    //key出现次数 count() map中其返回值只能说 0 or 1
    cout<<m.count(1)<<endl;

    //是否有key contains（）返回值 bool

    //修改
    //[]重载
    m[1] = "jason1_revised";//返回value引用，因此可修改
    cout<<m[1]<<endl;

    //迭代器修改 auto it = m.find(1);if(it != m.end()){it->second = "xxx"};

    //删除 erase()
    //key删 m.erase(1);
    //迭代器删 m.erase(it); 支持区间，左闭右开 返回删除位置的下一个位置迭代器

    /*
    遍历
    */
    //迭代器遍历
    for (auto it = m.begin(); it != m.end(); ++it) {

        cout << it->first << " "
             << it->second << endl;
    }

    //2范围for
    for (const auto& p : m) {

        cout << p.first << " "
             << p.second << endl;
    }

    for (auto [k,v] : m) {
        cout << k << " "
        << v<< endl;
    }

    //反向遍历
    for (auto it = m.rbegin(); it != m.rend(); ++it) {

        cout << it->first << " "
             << it->second << endl;
    }

    /*
    multimap ：
    1 不支持[]和at()，因为允许存在重复键，不支持这种唯一索引
    2 insert返回值为iterator，map为pair<iterator,bool>.因为允许存在重复键，因此不需要bool来表示键冲突
    3 equal_range 查找指定键key，返回值
    pair<
    multimap<int, string>::iterator,
    multimap<int, string>::iterator
    > 返回两个迭代器，一个指向指定键key的第一个位置迭代器，一个指向指定键key中最后一个相同key的下一个key位置
    */

    /*
    自定义排序
    与priority_queue set类似，自定义后，map<key , value , myCompare<key>>
    */

    /*
    迭代器失效规则
    仅删除元素会使迭代器失效，erase clear
    因为map非连续存储，新节点只需要新申请内存，若需要改变map中的指向关系，也只需要改变节点中left，right，parent指针的指向就行
    不需要移动对象位置，因此迭代器不会失效。
    */

    return 0;
}