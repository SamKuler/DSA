#include <iostream>
#include <cstdlib>
#include <cstdio>
#include <string.h>

using namespace std;

#pragma region Heap

template <typename T>
class Heap
{
private:
    int _size;
    int _capacity;
    T *_data;

public:
    Heap(int capacity)
    {
        _size = 0;
        _capacity = capacity;
        _data = new T[_capacity];
    }
    ~Heap()
    {
        delete[] _data;
    }
    void push(T val)
    {
        if (_size == _capacity)
        {
            _capacity <<= 1;
            T *new_data = new T[_capacity];
            memcpy(new_data, _data, _size * sizeof(T));
            delete[] _data;
            _data = new_data;
        }
        _data[_size++] = val;
        heapUp(_size - 1);
    }
    T pop()
    {
        T res = _data[0];
        _data[0] = _data[--_size];
        heapDown(0);
        return res;
    }
    void top()
    {
        return _data[0];
    }
    bool empty()
    {
        return _size == 0;
    }
    int size()
    {
        return _size;
    }

protected:
    void heapUp(int idx)
    {
        while (idx > 0)
        {
            int parent = (idx - 1) >> 1;
            if (_data[parent] > _data[idx])
            {
                swap(_data[parent], _data[idx]);
                idx = parent;
            }
            else
            {
                break;
            }
        }
    }
    void heapDown(int idx)
    {
        while (((idx << 1) + 1) < _size)
        {
            int lc = (idx << 1) + 1, rc = (idx << 1) + 2;
            int min = idx;
            if (lc < _size && _data[lc] < _data[min])
            {
                min = lc;
            }
            if (rc < _size && _data[rc] < _data[min])
            {
                min = rc;
            }
            if (min != idx)
            {
                swap(_data[min], _data[idx]);
                idx = min;
            }
            else
            {
                break;
            }
        }
    }
};

#pragma endregion

const int MAXN = 1e5 + 5, MAXM = 1e5 + 5;
const int MOD = 1e9 + 7;
int t[MAXN];
long long dis[MAXN];
long long num[MAXN];
bool vis[MAXN];
int head[MAXN], cnt;
struct Edge
{
    int to;
    int next;
} edge[MAXM<<1];// 第一次九成测开小了（悲），由于添加边的时候是双向的，所以边数要乘2
struct Node
{
    int idx;
    int dis;
    Node() {}
    Node(int idx, int dis) : idx(idx), dis(dis) {}
    bool operator>(const Node &rhs)
    {
        return dis > rhs.dis;
    }
    bool operator<(const Node &rhs)
    {
        return dis < rhs.dis;
    }
};//用于堆的节点，存储节点编号和单源最短路径
int n, m;
inline void add(int u, int v)
{
    edge[++cnt].to = v;
    edge[cnt].next = head[u];
    head[u] = cnt; // 链式前向星
}
inline void dijkstra(int source, int tar)//Dijkstra算法计算单源最短路径
{
    memset(dis, 0x7f, sizeof(dis));//初始化距离数组，松弛时取小

    Heap<Node> heap(n);
    dis[source] = t[source];
    num[source] = 1;
    heap.push(Node(source, dis[source]));
    while (!heap.empty())
    {
        Node cur = heap.pop();
        int u = cur.idx;
        if (vis[u])
        {
            continue;
        }
        vis[u] = true;
        for (int i = head[u]; i; i = edge[i].next)
        {
            int v = edge[i].to;
            if (dis[v] > dis[u] + t[v])//松弛操作，如果有更短的路径就更新
            {
                dis[v] = dis[u] + t[v];
                num[v] = num[u];//更新路径数量，因为这是由u得到的更短路径，故继承u的路径数量
                if (!vis[v])
                    heap.push(Node(v, dis[v]));
            }
            else if (dis[v] == dis[u] + t[v])//如果有多条最短路径，路径数量相加
            {
                num[v] = (num[v] + num[u]) % MOD;
            }
        }
    }
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &t[i]);
    }
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        add(u, v);
        add(v, u);
    }
    dijkstra(1, n);
    printf("%lld\n", dis[n]);
    printf("%lld\n", num[n] % MOD);
    return 0;
}