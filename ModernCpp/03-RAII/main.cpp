//
// Created by jason on 2026/12/26.
//
#include<iostream>
#include<utility>
#include<stdexcept>
using std::cout;
using std::endl;

/*
RAII:资源获取即初始化。
其核心思想是把资源的管理责任与对象的生命周期绑定起来。
- 构造函数负责获取资源。
- 对象存活期间负责管理资源。
- 析构函数负责释放资源。
*/

/*
移动语义 ： 转移资源管理权给新对象
基本语法    className(className&& other) noexcept;
            className operator=(className&& other) noexcept;
        传入声明类型 右值引用；值类别 纯右值，将亡值
总结做这几件事：
1.接受右值引用
2.接管资源
3.解除源对象的管理责任
*/
class Buffer {
    int* data;
    size_t size;
    size_t capacity;
public:
    explicit Buffer(size_t n);
    ~Buffer();

    //禁止拷贝构造
    Buffer(const Buffer& other) = delete;
    Buffer& operator=(const Buffer& other) = delete;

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
    Buffer a(100);
    Buffer b(200);

    a.print();
    b.print();

    b = std::move(a);

    a.print();
    b.print();
}