//
// Created by jason on 2026/12/23.
//
#include<iostream>
#include<array>

using namespace std;

/*
array : 定长数组，是对传统 C 风格数组的封装，提供了统一的 STL 容器接口。数组长度在编译器便固定，无法修改。
*/
template<typename T,size_t N>
void print(const array<T,N>& a) {
    for (int i = 0 ; i < N ; i++) {
        cout<<a[i]<<" ";
    }cout<<endl;

}
int main() {

    array<int,5> a{1,2,3,4,5};
    //访问[] at() front() back() data()
    auto p = a.data(); //return int*
    cout<<*p<<endl;
    cout<<*(p+2)<<endl;

    /*
    容量
    size() return 元素数量
    max_size() return 最大元素数量
    empty() return bool
     */

    //fill() 所有元素赋指定值
    array<int,5> a1{};
    a1.fill(1);
    for (const auto& x : a1) {
        cout << x <<" ";
    }cout<<endl;

    //swap()
    a.swap(a1); //注意与vector::swap()的区别，vector中，直接交换指向存储空间的指针，array逐个交换元素
    print(a);
    print(a1);

    

    return 0;
}