//
// Created by jason on 2026/12/20.
//
#include<iostream>
#include<stack>

using namespace std;

/*
stack 是一种遵循后进先出（LIFO，Last In First Out）原则的数据结构。
只允许在栈顶进行插入、删除和访问操作。
stack 的本质——容器适配器
底层可使用deque vector，使用其部分接口来实现stack
源码模版：template <class _Tp, class _Container /*= deque<_Tp>*/
/*
 因此 stack<int> s; 和 stack<int,deque<int>> s; 等价
 也可以 stack<int,vector<int>> s; 默认使用deque 因为其使用非连续内存存储数据 扩容不改变原元素内存地址，不会导致原有元素引用失效
 */
void print( stack<int> st) {
    while (!st.empty()) {
        int x = st.top();
        st.pop();
        cout << x << " ";
    }cout<<endl;
}

int main() {
    /*
     stack的构造与初始化
     */
    //默认
    stack<int> st1;
    //拷贝构造
    st1.push(1);
    st1.push(2);
    stack<int> st2(st1);
    print(st2);

    /*
     入栈 push() 返回值 void
     出栈 pop() 返回值 void
     获取栈顶元素 top() 返回值 T&
     判空 empty() 空返回true
     获取元素个数 size() 返回值int
     空栈不能使用top() pop()
     */

    /*
    stack不支持迭代器与范围for循环
     */
    //st1 =  2    1
    //      top
    //遍历方法1 破坏性遍历
    /*
     while (!st1.empty()) {
        cout << st1.top() << " ";
        st1.pop();
    }遍历结束 原st1元素均销毁
    */
    //遍历方法2 拷贝遍历
    stack<int> tmp(st1);
    while (!tmp.empty()) {
        cout<<tmp.top()<<" ";
        tmp.pop();
    }cout<<endl;

    /*
    stack元素清空
    */
    //循环清空
    /*
    while(!st1.empty()){
        st1.pop();
    }
    */

    /*
     空栈赋值
     st1 = stack<int>(); or st1 = {};
     */

    /*
     push() 和 emplace()
     */
    //自定义类
    class Person {
    public:
        string name;
        int age;

        Person(const string& n, int a)
            : name(n), age(a) {
            cout << "构造函数执行" << endl;
        }

        Person(const Person& other)
            : name(other.name), age(other.age) {
            cout << "拷贝构造函数执行" << endl;
        }
    };
    //push() 需要先有一个创建好的对象，再拷贝构造一个相同对象，将其压入栈顶
    stack<Person> stPerson;
    Person p("jason",23);
    stPerson.push(p);
    cout<<endl;
    //emplace() 直接传入创建对象所需参数，在容器存储位置直接创建对象
    stPerson.emplace("jason2",23);



    return 0;
}