#include <iostream>
#include <string>
#include <utility>

using std::cout;
using std::endl;

/*
表达式 ： 具备两个不同维度的属性
        1.类型：表达式涉及什么类型的数据。
        2.值类别：表达式以什么方式表示一个对象或值。
*/

/*
值类别 ：
1.左值：表示一个具有明确身份，可以被反复访问的对象
int a = 10;
const int b = 20;

int* p = &a;

int arr[3] = {1, 2, 3};

string str = "hello";
a，b，p，arr[0]，str[0]都是左值

2.纯右值：用于计算一个值，或者初始化一个对象
数值字面量 10，'a',true,3.14,nullptr
int a = 10；10就是纯右值
int a = 10；int b = 20；int c = a + b；a+b就是纯右值
临时对象表达式：string("hello");vector<int>{1, 2, 3};Person();
按值返回的函数表达式

3.将亡值：表示一个具有明确身份，同时可以被当作资源可复用对象来处理的表达式。
string s = "hello";
std::move(s); // 是将亡值
*/

/*
1.普通左值引用 T& 只能绑定左值
2.常量左值引用 const T& 可以绑定左值，右值，将亡值。绑定右值时，会使临时对象生命周期延长到常量左值引用对象的生命周期结束为止
3.普通右值引用 T&& 可以绑定纯右值和将亡值，会使临时对象生命周期延长到普通右值引用对象的生命周期结束为止
                 同时注意，右值引用的变量名作为表达式时是左值，因为其作为具体对象，可以反复访问，这符合左值定义。

*/
void test(std::string& s) {
    cout << "A: 普通左值引用" << endl;
}

void test(const std::string& s) {
    cout << "B: 常量左值引用" << endl;
}

void test(std::string&& s) {
    cout << "C: 右值引用" << endl;
}

int main() {
    std::string s = "hello"; //s : 左值

    const std::string cs = "world";// cs : const 左值

    std::string&& r = std::move(s);// r ： 左值 ， std::move(s) : 将亡值

    test(s);                  // 1 调用 A
    test(cs);                 // 2 调用 B
    test(std::string{"abc"});      // 3 调用 C
    test(std::move(s));       // 4调用 C
    test(r);                  // 5调用 A
    test(std::move(r));       // 6调用 C
    test(std::move(cs));      // 7调用 B

    cout << s << endl; // "hello"

    cout << std::boolalpha << (&s == &r) << endl; //true

    return 0;
}