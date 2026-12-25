//
// Created by jason on 2026/12/18.
//
#include<iostream>
#include<vector>

using namespace std;

void printVec(vector<int>& v)  {
    for (auto it = v.begin();it != v.end();it++) {
        cout<<*it<<" ";
    }cout<<endl;
}

//创建一个 5×5 的邻接矩阵，初始值为 -1，主对角线为 0，并实现addEdge和print
class graph {
    vector<vector<int>> edges;
    int vertices = 0;
public:
    graph(int n):vertices(n),edges(n,vector<int>(n,-1)) {
        for (int i = 0 ; i < vertices; i++) {
            edges[i][i] = 0;
        }
    }
    //添加一条u到v，权重为w的边
    void addEdge(int u , int v , int w) {
        if (u < 0 || u >= vertices || v < 0 || v >= vertices) {
            cout<<"Invalid vertex number"<<endl;
            return;
        }
        edges[u][v] = w;
    }

    void print() {
        for (const auto& row : edges) {
            for (int val : row) {
                cout<<val<<"\t";
            }
            cout<<endl;
        }
    }
};

int main() {
    /*
     vector的创建
     */
    // 1.创建空容器
    vector<int> v1;

    // 2.创建包含5个元素的容器，元素均为0
    vector<int> v2(5);

    // 3.创建包含5个元素的容器，元素均为10
    vector<int> v3(5, 10);

    // 4.列表初始化，创建的v4初始元素就是{1,2,3,4,5}
    vector<int> v4{1, 2, 3, 4, 5};

    // 5.拷贝构造
    vector<int> v5(v4);

    // 6.拷贝初始化
    vector<int> v6 = v4;

    // 7.区间构造,注意end()为最后一个元素的后一个位置
    vector<int> v7(v4.begin(), v4.end());

    /*
     vector的元素访问
     */
    vector<int> v = {1,2,3,4,5};
    cout<<v[0]<<endl;
    cout<<v.at(0)<<endl;//at()带越界检查的范围，越界抛throw
    cout<<v.front()<<endl;
    cout<<v.back()<<endl;
    //可以通过访问修改元素，因为对于非const vector，返回的是引用
    v[0]=1001;
    cout<<v[0]<<endl;

    /*
     vector的遍历
     */
    //1.for
    for (int i = 0;i < v.size();i++) {
        cout<<v[i]<<" ";
    }cout<<endl;

    //2.范围for
    for (const auto& i : v) {
        cout<<i<<" ";
    }cout<<endl;

    //3.迭代器遍历
    //begin() : 指向第一个元素，可以通过*拿到第一个元素
    //end() : 指向最后一个元素的后一个位置，可以*(v.end()-1)拿到最后一个元素
    //auto简化 for(auto it = v.begin();it != v.end();it++){}
    for (vector<int>::iterator it = v.begin();it != v.end();it++) {
        cout<<*it<<" ";
    }cout<<endl;

    cout<<*(v.end()-1)<<endl;

    /*
     vector的插入与删除
     尾插        push_back()
     尾删        pop_back() 返回值是void，如果想获取，先获取，再pop
     指定位置插入 insert(位置（迭代器），插入值)
                可以插入多个元素 v.insert(v.begin(), 3, 99);表示头部插入3个99
     指定位置删除 erase(位置（迭代器）)
                支持区间删除erase（其实位置（迭代器），终止位置（迭代器）），遵循左闭右开，即删除终止位置前一个元素停止
     清空        clear(),清空所有元素，但保留容量
     */

    /*
     容量管理
     */
    //reserve()
    //vector<int> v = {1001,2,3,4,5};
    v.reserve(100);
   
    cout<<v.capacity()<<endl;
    //v.resize(2);
    //printVec(v);
    v.resize(8,100);
    printVec(v);

    /*
     扩容导致迭代器失效
     */
    //vector<int> v={1001 2 3 4 5 100 100 100 };
    vector<int>(v).swap(v);
    auto it = v.begin()+1;
    v.push_back(200);
    printVec(v);
    //cout<<*it<<" "; 迭代器失效了，此时push_back发生了扩容，it指向的原元素已经被释放了。

    /*
     二维vector
     */
    vector<vector<int>> vMatrix(3,vector<int>(4,0));//创建一个三行四列矩阵，值初始化为0
    //聚合初始化
    struct Edge {
        int vertex;
        int weight;
    };
    vector<vector<Edge>> vMatrixList(5);
    //往vMatrixList第一个元素（类型为vector<Edge>）的尾部插入一个Edge对象
    //{1,2}相当于初始化列表，创建一个Edge对象，1赋值给vertex，2赋值给weight
    vMatrixList[0].push_back({1,2});



    graph g(5);

    g.addEdge(0, 1, 10);
    g.addEdge(0, 2, 20);
    g.addEdge(1, 3, 30);
    g.addEdge(2, 4, 40);
    g.addEdge(3, 4, 50);

    g.print();
    return 0;
}