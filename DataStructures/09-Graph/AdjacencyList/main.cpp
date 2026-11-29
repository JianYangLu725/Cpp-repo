//
// Created by jason on 2026/11/29.
//
#include<iostream>
#include<stdexcept>
using namespace std;

/*
 vertexNode ：表示一个顶点节点，包含顶点编号，以及该顶点的一个边节点链表的头节点指针firstEdge*
 edgeNode   ：表示一个边节点，包含该边指向的顶点编号，边权重，以及指向的下一个边节点的地址（链表）
 nodes      ：表示存储元素类型为vertexNode*的数组，即每个顶点的地址

 邻接表即使用vertexNode*数组存储每个顶点地址，每个顶点内部包含一个firstEdge*变量，这表示一个链表的头节点
 初始化为nullptr这表示该顶点还没有边
 添加边时使用头插法：先申请一个edgeNode类型内存给newNode，定义好边节点的vertex，weight，next变量
                  选择要连接到的节点，指向它的firstEdge：newNode->next = nodes[i].firstEdge;
                  再将该节点的firstEdge更新为newNode实现头插法：node[i].firstEdge = newNode;
 */
class graph {
    struct edgeNode {
        int vertex;
        int weight;
        edgeNode* next;

        edgeNode(int v,int w):vertex(v),weight(w),next(nullptr){}
    };

    struct vertexNode {
        int vertex;
        edgeNode* firstEdge;
    };
    int vertices;
    vertexNode* nodes;

public:
    graph():graph(1001){}
    graph(int numVertices) {
        vertices = numVertices;
        nodes = new vertexNode[numVertices];

        for (int i = 0 ; i < numVertices ; i++) {
            nodes[i].vertex = i;
            nodes[i].firstEdge = nullptr;
        }
    }
    ~graph() {
        for (int i = 0 ; i < vertices ; i++) {
            edgeNode* cur = nodes[i].firstEdge;
            while (cur != nullptr) {
                edgeNode* tmp = cur;
                cur = cur->next;
                delete tmp;
            }
        }
    }

    /*
     u:起点
     v:终点
     w:权重
     */
    void addEdge(int u,int v,int w) {
        edgeNode* newEdge = new edgeNode(v,w);
        newEdge->next = nodes[u].firstEdge;
        nodes[u].firstEdge = newEdge;
    }

    void printGraph() {
        for (int i = 0; i < vertices; i++) {
            edgeNode* curr = nodes[i].firstEdge;
            cout << "Vertex " << i << ": ";
            while (curr) {
                cout << curr->vertex << " (" << curr->weight << ") ";
                curr = curr->next;
            }
            cout << endl;
        }
    }
};

int main() {

    graph graph(5);

    graph.addEdge(0, 1, 4);
    graph.addEdge(0, 2, 2);
    graph.addEdge(1, 2, 3);
    graph.addEdge(2, 3, 4);
    graph.addEdge(3, 4, 2);

    graph.printGraph();

    return 0;
}


