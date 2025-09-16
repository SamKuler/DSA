#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <functional>
#include <climits>

using namespace std;

const int MAXD = 5;
const int MAXN = 1e5 + 5;
int d, n, q;
struct Node
{
    int x[MAXD];

    Node *left;
    Node *right;
    int lrange;
    int rrange;
} pts[MAXN], *root;
inline int read()
{
    int res = 0, k = 1;
    char c = getchar();
    while (!isdigit(c))
    {
        if (c == '-')
            k = -1;
        c = getchar();
    }
    while (isdigit(c))
    {
        res = (res << 1) + (res << 3) + c - 48;
        c = getchar();
    }
    return res * k;
}
template <typename T>
T *quickSelect(T *arr, int len, int k, function<bool(T, T)> cmp) // find the kth element in arr[0->len-1]
{
    int pivot = rand() % len;
    swap(arr[pivot], arr[len - 1]);
    int i = 0, j = len - 2;
    while (i <= j)
    {
        if (cmp(arr[i], arr[len - 1]))
            i++;
        else
            swap(arr[i], arr[j--]);
    }
    swap(arr[i], arr[len - 1]);
    if (i == k)
        return &arr[i];
    else if (i < k)
        return quickSelect(arr + i + 1, len - i - 1, k - i - 1, cmp);
    else
        return quickSelect(arr, i, k, cmp);
}
void build_kd_tree(Node *&p, int l, int r, int dim)
{
    //[l,r] is the range of the points
    if (l > r)
        return;
    int mid = (l + r) >> 1;
    p = quickSelect<Node>(pts + l, r - l + 1, (r - l) / 2, [dim](Node a, Node b)
                          { return a.x[dim] < b.x[dim]; });
    if (r - l > 8)
    {
        build_kd_tree(p->left, l, mid - 1, (dim + 1) % d);
        build_kd_tree(p->right, mid + 1, r, (dim + 1) % d);
    }
    else
    {
        p->left = p->right = NULL;
        p->lrange = l;
        p->rrange = r;
    }
}
inline long long getDist(const Node &a, const Node &b)
{
    long long ans = 0;
    for (int i = 0; i < d; i++)
        ans += (long long)(a.x[i] - b.x[i]) * (a.x[i] - b.x[i]);
    return ans;
}
void query(Node *p, Node target, int dim, long long &ans)
{
    if (p == NULL)
        return;
    long long dis = getDist(*p, target);
    ans = min(ans, dis);
    if (p->left == NULL && p->right == NULL)
    {
        for (int i = p->lrange; i <= p->rrange; i++)
        {
            dis = getDist(pts[i], target);
            ans = min(ans, dis);
        }
    }
    else
    {
        long long delta = target.x[dim] - p->x[dim];
        if (delta < 0)
        {
            query(p->left, target, (dim + 1) % d, ans);
            if (delta * delta < ans)
                query(p->right, target, (dim + 1) % d, ans);
        }
        else
        {
            query(p->right, target, (dim + 1) % d, ans);
            if (delta * delta < ans)
                query(p->left, target, (dim + 1) % d, ans);
        }
    }
}
int main()
{
    srand(time(NULL));
    d = read();
    n = read();
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < d; j++)
        {
            pts[i].x[j] = read();
        }
    }
    build_kd_tree(root, 0, n - 1, 0);
    q = read();
    for (int i = 0; i < q; i++)
    {
        Node target;
        for (int j = 0; j < d; j++)
        {
            target.x[j] = read();
        }
        long long ans = LONG_LONG_MAX;
        query(root, target, 0, ans);
        printf("%lld\n", ans);
    }
    return 0;
}