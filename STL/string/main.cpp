//
// Created by jason on 2026/12/19.
//
#include<iostream>
#include<string>

using namespace std;
//判断回文字符串
bool isPalindrome(const string& s) {
 if (s.empty()) {
  return true;
 }

 auto left = s.begin();
 auto right = s.end()-1;

 while (left != right) {

  if (*left != *right) {
   return false;
  }

  left++;
  right--;

 }
 return true;
}

//统计子字符串出现次数
int countSubstring(const string& s,const string& target) {
 if (target.empty()||s.empty()) {
  return 0;
 }

 int res = 0;

 size_t pos = 0;

 while (s.find(target,pos)!= string::npos) {
  res++;
  pos = s.find(target,pos) + target.length();
 }
 return res;
}

//字符串分割函数 不使用stringstream
vector<string> split(const string& s, char delimiter) {

 vector<string> res;

 size_t start = 0;
 size_t pos = s.find(delimiter,start);

 while (pos != string::npos) {

  res.push_back(s.substr(start,pos));

  start = pos + 1;
  pos = s.find(delimiter,start);

 }

 res.push_back(s.substr(start));

 return res;
}
int main() {
    /*
     string的构造与初始化
     */
    //string对象末尾维护一个\0
    string s1;                  // 空字符串

    string s2("hello");         // 使用C风格字符串构造

    string s3 = "hello";        // 常用写法

    string s4(s3);              // 拷贝构造

    string s5(5, 'a');          // aaaaa

    string s6("hello", 3);      // hel

    string s7(s3, 1, 3);       // ell n表示字符数量，不是结束位置，n=3表示从pos=1开始，往后3个字符

    string s8{'a', 'b', 'c'};   // abc

    /*
     string的访问
     */
    string s = "Hello World";
    cout<<s.front()<<endl;
    cout<<s.back()<<endl;
    cout<<s.at(1)<<endl;
    cout<<s.data()<<endl;//获取底层字符串数组的指针,返回char*
    cout<<s.c_str()<<endl;//c风格指针,返回const char*

    /*
     string的大小与容量
     size（）返回有效字符数量
     length（） 与size（）相同
     capacity（）返回容量
     empty（）判空 空返回true
     clear（）清空字符串
     reserve（n）预留容量
     resize（）修改有效字符数量
     shrink_to_fit（）请求收缩容量
     */
    //string s = "Hello World";
    s.resize(20,'x');//Hello Worldxxxxxxxxx
    cout<<s.data()<<endl;
    s.resize(11);
    cout<<s.data()<<endl;

    /*
     string的增删改
     push_back()尾插字符 注意是字符 无法插入字符串
     pop_back()尾删字符
     append("content")or append(other string , pos , n)尾拼 可拼字符串
     + +=  string s = "hello" + "world"; err!
     insert(pos , "content") 指定位置插入
     erase(pos , n) n:删除个数 不写n，会一直删到底
                    迭代器使用 erase(s.begin()+i)删除下标为i的元素
                             erase(s.begin()+i,s.begin()+j) 删除下标i到j-1位置的元素
     replace(pos,n,"content")新字符串的长度不需要与原字符数量相同。
     assign("new content")重新赋值
     */

    /*
     string的查找
     find("target char") 返回第一次匹配字符的下标
     fing("target string")返回匹配字符串第一个字符的下标
     */
     //s = "Hello World"
     size_t pos = s.find("python");//查找不到的情况
     cout<<pos<<endl;//查找不到，find()返回npos = -1，由于size_t是无符号整数类型，-1 转换后就变成了该类型能够表示的最大值。
     //使用string::npos判断是否找到
     //string::npos 是string的一个静态常量 -1
     if (pos != string::npos) {
      cout<<"找到了字符串"<<endl;
     }else {
      cout<<"没有该字符串"<<endl;
     }
     //指定位置查找
     cout<<s.find('o',6)<<endl;

     /*
      string的截取 substr(begin_pos , n)
      */
      //s = "Hello World"
      string sub = s.substr(0,5);//不加n截取到末尾
      cout<<sub<<endl;

 /*
  find() and substr() usage
 */
 string sUser = "username = jason";
 size_t posUser = sUser.find('=');

 if (posUser != string::npos) {

  string key = sUser.substr(0,posUser);
  string value = sUser.substr(posUser+1);

  cout<<key<<'='<<value<<endl;

 }

/*
 string的比较
 ==
 ！=
 < 从两个string对象的首字符开始比，直到出现不同，又该不同的两个字符的大小直接决定string大小
 >
 */

/*
 string的遍历
 */
 //s = "Hello World"
 //下标遍历
 for (int i = 0; i < s.size(); i++) {
  cout<<s[i]<<endl;
 }
 //迭代器遍历
 for (auto it = s.begin() ; it != s.end() ; it++) {
  cout<<*it<<endl;
 }
 //范围for遍历
 for(char c : s) {
  cout<<c<<endl;
 }
 //取引用，可修改
 for (char& c : s) {
  cout<<c<<endl;
 }
 //反向遍历
 for (auto it = s.rbegin() ; it != s.rend() ; it++) {
  cout<<*it<<endl;
 }

 /*
  string 与  C风格字符串互相转换
  */
 //char* 转 string
char arr[] = "hello";
 string sArr = arr;//深拷贝，各自管理自己的内存
 arr[0] = 'H';
 cout<<sArr<<endl;

 //string 转 const char*
const char* arrS = s.c_str();//相当于浅拷贝
 //delete[] arrS; err : arrS的内存空间由s管理

 //同理，当s进行扩容等操作进行深拷贝后，指针失效，
 /*
  err:
 const char* p = s.c_str();

s.reserve(s.capacity() + 100);

cout << p << endl;
  */
 return 0;
}