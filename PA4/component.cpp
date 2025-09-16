#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <string.h>

using namespace std;

#pragma region LeftistHeap

template <typename T> // 左偏堆，小根堆
class LeftistHeap
{
private:
    struct Node
    {
        T key;
        int npl;
        Node *left, *right;
        Node(const T &key) : key(key), npl(0), left(nullptr), right(nullptr) {}
        Node() : npl(0), left(nullptr), right(nullptr) {}
    };
    Node *root;
    int _size;

private:
    Node *merge(Node *h1, Node *h2)
    {
        if (!h1 || !h2)
            return h1 ? h1 : h2;
        if (h1->key > h2->key) // h1作为根，保证根的值最小
            swap(h1, h2);
        // 递归合并
        h1->right = merge(h1->right, h2);
        // 保证左偏性质
        if (!h1->left || (h1->left->npl < h1->right->npl))
            swap(h1->left, h1->right);
        // 更新npl
        h1->npl = h1->right ? h1->right->npl + 1 : 1;
        return h1;
    }
    void clear(Node *node)
    {
        if (node == nullptr)
            return;
        clear(node->left);
        clear(node->right);
        delete node;
    }

public:
    LeftistHeap() : root(nullptr), _size(0) {}
    ~LeftistHeap()
    {
        clear(root);
        _size = 0;
    }
    void insert(const T &key)
    {
        Node *node = new Node(key);
        root = merge(root, node);
        _size++;
    }
    void pop()
    {
        Node *node = root;
        root = merge(root->left, root->right);
        delete node;
        _size--;
    }
    T top() { return root->key; }
    int size() { return _size; }
    bool empty() { return !_size; }
    void merge(LeftistHeap &heap) // 合并两个左偏堆，将heap的root置空，避免重复析构
    {
        root = merge(root, heap.root);
        _size += heap._size;
        heap.root = nullptr;
        heap._size = 0;
    }
};

#pragma endregion

const int MAXN = 1e6 + 5;
int n, m, k, q;
int fa[MAXN];                // 并查集
LeftistHeap<int> heap[MAXN]; // 每个连通块的堆

int find(int x) // 并查集查询
{
    return x == fa[x] ? x : fa[x] = find(fa[x]);
}
void merge(int x, int y) // 并查集合并，并且合并两个堆
{
    int px = find(x), py = find(y);
    if (px != py)
    {
        if (heap[px].size() < heap[py].size())
            swap(px, py);
        fa[py] = px;
        heap[px].merge(heap[py]);
        while (heap[px].size() > k) // 保留堆中最大的k个元素
            heap[px].pop();
    }
}
int query(int x) // 查询连通块中的第k大元素
{
    int px = find(x);
    return heap[px].size() < k ? -1 : heap[px].top();
}
int main()
{
#ifndef _OJ_
    freopen("component.in", "r", stdin);
#endif
    scanf("%d%d%d%d", &n, &m, &k, &q);
    for (int i = 1; i <= n; i++)
    {
        int val;
        scanf("%d", &val);
        fa[i] = i;
        heap[i].insert(val);
    }
    while (m--)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        merge(u, v);
    }
    while (q--)
    {
        int op, u, v;
        scanf("%d%d", &op, &u);
        if (op == 1)
        {
            scanf("%d", &v);
            merge(u, v);
        }
        else
        {
            printf("%d\n", query(u));
        }
    }
    return 0;
}