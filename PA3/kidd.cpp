#include <iostream>
#include <cstdlib>
#include <cstdio>

using namespace std;

const int MAXM = 200010;

struct Cmdd
{
    char cmd;
    long long lp;
    long long rp;
} ops[MAXM];
struct ElementInterval
{
    long long l;
    long long r;
} ei[MAXM << 2];
long long pts[MAXM << 1];
// seg tree node struct separated
long long sum[MAXM << 4];
int lazy[MAXM << 4];
int lrange[MAXM << 4], rrange[MAXM << 4];
long long len[MAXM << 4];
// common variables
int n, m, cnt;

inline void initialize_points()
{
    // sort to get basic points
    qsort(pts, cnt, sizeof(long long), [](const void *a, const void *b) -> int
          { return *(long long *)a - *(long long *)b; });
    // remove duplicate points
    int new_cnt = 1;
    for (int i = 1; i < cnt; i++)
    {
        if (pts[i] != pts[i - 1])
        {
            pts[new_cnt++] = pts[i];
        }
    }
    cnt = new_cnt; // cnt for unique points count
}
/*
because the change cover on the closed interval [a,b],
so we need to separate it to [a,a],[a+1,b-1],[b,b]
*/
inline void get_ei()
{
    int ei_cnt = 0;
    for (int i = 0; i < cnt; i++)
    {
        ei[++ei_cnt].l = pts[i]; //[a,a]
        ei[ei_cnt].r = pts[i];
        if (i + 1 < cnt && pts[i + 1] - pts[i] > 1) //[a+1,b-1]
        {
            ei[++ei_cnt].l = pts[i] + 1;
            ei[ei_cnt].r = pts[i + 1] - 1;
        }
    }
    cnt = ei_cnt; // now cnt for element interval count
}
void build_seg_tree(int curIdx, int l, int r)
{
    lrange[curIdx] = l, rrange[curIdx] = r; // l,r for ei index.[l,r]
    if (l == r)                             // leaf node
    {
        len[curIdx] = ei[r].r - ei[r].l + 1;
        return;
    }
    int mid = (l + r) >> 1;
    build_seg_tree(curIdx << 1, l, mid);         // left child
    build_seg_tree(curIdx << 1 | 1, mid + 1, r); // right child
    len[curIdx] = len[curIdx << 1] + len[curIdx << 1 | 1];
}
// as the point itself is a closed interval, get the index by the rank the element interval
inline int getEIIdx(long long p)
{
    // binary search
    int l = 1, r = cnt;
    //[l,r]
    while (l < r - 1)
    {
        int mid = (l + r) >> 1;
        if (ei[mid].l <= p)
        {
            l = mid;
        }
        else
        {
            r = mid;
        }
    }
    return l;
}
inline void maintain(int curIdx)
{
    if (lazy[curIdx])
    {
        sum[curIdx << 1] += len[curIdx << 1] * lazy[curIdx];
        sum[curIdx << 1 | 1] += len[curIdx << 1 | 1] * lazy[curIdx];
        lazy[curIdx << 1] += lazy[curIdx];
        lazy[curIdx << 1 | 1] += lazy[curIdx];
        lazy[curIdx] = 0;
    }
}
void update(int curIdx, int l, int r)
{
    if (lrange[curIdx] >= l && rrange[curIdx] <= r) // ei is in the range, lazy update
    {
        sum[curIdx] += len[curIdx]; // add 1 to all elements in the range
        lazy[curIdx] += 1;          // not update children
        return;
    }
    // not in the range, update lazy first
    maintain(curIdx);
    // update children
    int mid = (lrange[curIdx] + rrange[curIdx]) >> 1;
    if (l <= mid)
    {
        update(curIdx << 1, l, r);
    }
    if (r > mid)
    {
        update(curIdx << 1 | 1, l, r);
    }
    // update self
    sum[curIdx] = sum[curIdx << 1] + sum[curIdx << 1 | 1];
}
long long query(int curIdx, int l, int r)
{
    if (lrange[curIdx] >= l && rrange[curIdx] <= r) // ei is in the range
    {
        return sum[curIdx];
    }
    // not in the range, update first
    maintain(curIdx);
    long long res = 0;
    int mid = (lrange[curIdx] + rrange[curIdx]) >> 1;
    if (l <= mid)
    {
        res += query(curIdx << 1, l, r);
    }
    if (r > mid)
    {
        res += query(curIdx << 1 | 1, l, r);
    }
    return res;
}
int main()
{
    // #ifndef _OJ_
    //     freopen("kidd.in", "r", stdin);
    // #endif
    scanf("%d %d", &n, &m);
    for (int i = 0; i < m; i++)
    {
        scanf(" %c%lld%lld", &ops[i].cmd, &ops[i].lp, &ops[i].rp);
        pts[cnt++] = ops[i].lp;
        pts[cnt++] = ops[i].rp;
    }
    initialize_points();
    get_ei();
    build_seg_tree(1, 1, cnt); // ei index starts from 1 to cnt
    for (int i = 0; i < m; i++)
    {
        if (ops[i].cmd == 'H')
        {
            // H, update
            update(1, getEIIdx(ops[i].lp), getEIIdx(ops[i].rp));
        }
        else
        {
            // Q, query
            printf("%lld\n", query(1, getEIIdx(ops[i].lp), getEIIdx(ops[i].rp)));
        }
    }
    return 0;
}