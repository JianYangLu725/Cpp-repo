//
// Created by jason on 2026/12/26.
//
#include<iostream>
#include<utility>
#include<stdexcept>
#include<algorithm>

using std::cout;
using std::endl;

/*
实现03-RAII未实现的拷贝构造
当自定义类Buffer拥有自己管理的内存空间时（int* data），如果未用delete禁止拷贝构造，也未实现其拷贝函数时
编译器会隐式生成一个拷贝构造函数
Buffer(const Buffer& other)
    : data(other.data),
      size(other.size) {}
这实际上发生了浅拷贝，将other中的data指针赋值给了this中的data，这使得两个对象data指针相同，指向了同一块内存空间
在后续析构时，会发生重复释放，产生未定义行为
或者释放了a的内存，但b仍然指向a原来的内存空间，这使得b内的data成为悬空指针。
这是现代C++开发中的三法则和五法则。意思是在创建自定义类时，需要考虑它的拷贝，移动函数实现
| 特殊成员函数 | 负责的事情 |
| 析构函数 | 释放资源 |
| 拷贝构造 | 初始化并复制资源 |
| 拷贝赋值 | 替换为资源副本 |
| 移动构造 | 初始化并接管资源 |
| 移动赋值 | 替换为接管的资源 |
*/

/*
在使用stl容器作为内存管理工具时，无需自己实现拷贝和移动函数，因为stl标准库内已有实现，编译器会自行调用
这是零法则
*/
class Buffer {
    int* data;
    size_t size;
    size_t capacity;
public:
    explicit Buffer(size_t n);
    ~Buffer();

    //拷贝构造--深拷贝
    Buffer(const Buffer& other) ;
    Buffer& operator=(const Buffer& other) ;

    //移动构造
    Buffer(Buffer&& other) noexcept;

    //移动赋值
    Buffer& operator=(Buffer&& other) noexcept;

    //
    int& operator[](size_t i) {
        return data[i];
    };

    //尾插
    void push_back(int val) {
        data[size]  = val;
        ++size;
    } ;

    // 获取数组大小
    size_t getSize() const;

    // 获取数组地址
    int* getData();

    // 打印对象信息
    void print() const;
};

Buffer::Buffer(const Buffer& other) {
    data = other.size ? new int[other.capacity] : nullptr;
    size = other.size;

    if (size > 0) {
        std::copy_n(other.data,size,data);
    }
}

Buffer& Buffer::operator=(const Buffer& other) {
    if (this != &other) {
        //1.申请新内存
        int* new_data = other.size ? new int[other.capacity] : nullptr;

        //2.复制数据
        for (size_t i = 0; i < other.size; ++i) {
            new_data[i] = other.data[i];
        }

        //3.释放旧内存
        delete[] data;

        data = new_data;
        size = other.size;

        return *this;
    }else {
        return *this;
    }
}

Buffer::Buffer(size_t n) {
    data = new int[n]{};
    size = 0;
    capacity = n;
    cout<<"构造函数调用"<<endl;
}

Buffer::~Buffer() {
    delete[] data;
    cout<<"析构函数调用"<<endl;
}

Buffer::Buffer(Buffer&& other)noexcept {
    this->data = other.data;
    this->size = other.size;
    this->capacity = other.capacity;
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
}

Buffer& Buffer::operator=(Buffer&& other) noexcept {
    if (this != &other) {
        delete[] this->data;

        this->data = other.data;
        this->size = other.size;
        this->capacity = other.capacity;

        other.data = nullptr;
        other.size = 0;
        other.capacity = 0;

        return *this;
    }else {
        return *this;
    }
}

size_t Buffer::getSize() const {
    return size;
}

int* Buffer::getData() {
    return data;
}

void Buffer::print() const {
    cout<<&data<<endl;
}












int main() {

    return 0;
}