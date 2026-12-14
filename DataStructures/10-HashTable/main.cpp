//
// Created by jason on 2026/12/14.
//
#include<iostream>
#include<stdexcept>
#include<string>
#include<functional>
using namespace std;

template<class K,class V>
class HashTable {
    //链表节点
    struct Node {
        K key;
        V value;
        Node* next;

        Node(const K & k,const V & v):key(k),value(v),next(nullptr){}
    };

    Node** buckets;
    size_t size;
    size_t capacity;

    size_t hash(const K& key) const;//哈希函数
public:
    explicit HashTable(size_t capacity = 10);
    ~HashTable();
    //禁止浅拷贝
    HashTable(const HashTable& other) = delete;
    HashTable& operator=(const HashTable& other) = delete;

    bool insert(const K& key,const V& value);
    bool remove(const K& key);
    bool update(const K& key,const V& value);
    const V* find(const K& key) const;

    bool contains(const K& key) const;
    size_t getSize() const;
    size_t getCapacity() const;

    bool empty() const;
    double loadFactor() const;

    void clear();
    void print() const;
};

template<class K,class V>
HashTable<K,V>::HashTable(size_t capacity):size(0){
    if (capacity <= 0) {
        throw std::invalid_argument("capacity must be greater than 0");
    }
    this->capacity = capacity;
    buckets = new Node*[capacity]{};//创建一个指针数组，数组元素类型Node*,初始化为nullptr
}

template<class K,class V>
HashTable<K,V>::~HashTable() {
    clear();
    delete[] buckets;
}

template<class K,class V>
size_t HashTable<K,V>::hash(const K& key)const {
    return std::hash<K>{}(key) % capacity;
}

template<class K,class V>
const V* HashTable<K,V>::find(const K& key)const {
    size_t index = hash(key);
    const Node* p = buckets[index];

    while (p) {
        if (p->key == key) {
            return &p->value;   //取地址
        }
        p = p->next;
    }
    return nullptr;
}

template<class K,class V>
bool HashTable<K,V>::contains(const K& key)const {
    return find(key) != nullptr;
}

template<class K,class V>
bool HashTable<K,V>::insert(const K& key,const V& value) {
    if (contains(key)) {
        throw std::invalid_argument("key already exists");
    }

    size_t index = hash(key);
    Node* newNode = new Node(key,value);

    //头插法
    newNode->next = buckets[index];
    buckets[index] = newNode;

    size++;

    return true;
}

template<class K,class V>
bool HashTable<K,V>::remove(const K& key) {
    size_t index = hash(key);

    Node* p = buckets[index];
    Node* pre = nullptr;

    while (p) {
        if (p->key == key) {
            if (pre == nullptr) {
                buckets[index] = p->next;
            }else {
                pre->next = p->next;
            }
            delete p;
            size--;

            return true;
        }

        pre = p;
        p = p->next;
    }
    return false;
}

template<class K,class V>
bool HashTable<K,V>::update(const K& key,const V& value) {
    size_t index = hash(key);
    Node* p = buckets[index];

    while (p) {
        if (p->key == key) {
            p->value = value;
            return true;
        }
        p = p->next;
    }
    return false;
}

template<class K,class V>
void HashTable<K,V>::clear() {
    for (size_t i = 0;i < capacity;i++) {
        Node* p = buckets[i];
        while (p) {
            Node* tmp = p;
            p = p->next;
            delete tmp;
        }
        buckets[i] = nullptr;
    }
    size = 0;
}

template<typename K, typename V>
size_t HashTable<K, V>::getSize() const {

    return size;
}

template<typename K, typename V>
size_t HashTable<K, V>::getCapacity() const {

    return capacity;
}


template<typename K, typename V>
bool HashTable<K, V>::empty() const {

    return size == 0;
}

template<typename K, typename V>
double HashTable<K, V>::loadFactor() const {

    return static_cast<double>(size) / capacity;
}

template<typename K, typename V>
void HashTable<K, V>::print() const {

    for (size_t i = 0; i < capacity; i++) {

        cout << "[" << i << "]: ";

        const Node* p = buckets[i];

        while (p != nullptr) {

            cout << "("
                 << p->key << ", "
                 << p->value << ") -> ";

            p = p->next;
        }

        cout << "nullptr\n";
    }
}

int main() {
    HashTable<int, string> table(5);

    // 插入
    table.insert(1001, "Tom");
    table.insert(1002, "Jack");
    table.insert(1006, "Alice");

    table.print();

    // 查找
    const string* result = table.find(1001);

    if (result != nullptr) {
        cout << "Find: " << *result << endl;
    }

    // 修改
    table.update(1001, "Mike");

    // 删除
    table.remove(1006);

    cout << "After update and remove:\n";

    table.print();

    cout << "Size: " << table.getSize() << endl;

    cout << "Load factor: " << table.loadFactor() << endl;

    return 0;
}