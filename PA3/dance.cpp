#include <iostream>
#include <cstdio>
#include <cstdlib>
using namespace std;

int n, m, rt, total, rotation = 0;
const int MAXN = 5e5 + 5, MAXM = 5e5 + 5;
struct Node
{
    int val;
    int p;
    int l, r;
    int size;
    int flip_tag;

} node[MAXN];
int ans[MAXN], cnt = 0;
void attachLeft(int p, int v)
{
    node[p].l = v;
    if (v)
        node[v].p = p;
}
void attachRight(int p, int v)
{
    node[p].r = v;
    if (v)
        node[v].p = p;
}
inline void updateSize(int v)
{
    node[v].size = node[node[v].l].size + node[node[v].r].size + 1;
}
inline void lazyDown(int v)
{
    if (node[v].flip_tag)
    {
        node[v].flip_tag = 0;
        if (node[v].l)
            node[node[v].l].flip_tag ^= 1;
        if (node[v].r)
            node[node[v].r].flip_tag ^= 1;
        node[v].l ^= node[v].r ^= node[v].l ^= node[v].r;
    }
}
inline int find(int kth) // find the k-th node, index from 1 to n
{
    int v = rt;
    while (v)
    {
        lazyDown(v);
        if (node[node[v].l].size + 1 == kth)
            break;
        if (kth <= node[node[v].l].size)
            v = node[v].l;
        else
        {
            kth -= node[node[v].l].size + 1;
            v = node[v].r;
        }
    }
    if (v == 0)
        return -1;
    else
        return v;
}
inline void splay(int v, int target = 0) // splay to the target's child. 0 means splay to the root
{
    while (node[v].p != target)
    {
        int p = node[v].p;
        int g = node[p].p;
        if (g == target) // single rotate
        {
            if (node[p].l == v) // v-p
            {
                attachLeft(p, node[v].r);
                attachRight(v, p);
            }
            else // p-v
            {
                attachRight(p, node[v].l);
                attachLeft(v, p);
            }
            if (!g)
                node[v].p = 0, rt = v;
            else if (node[g].l == p)
                attachLeft(g, v);
            else
                attachRight(g, v);
            updateSize(p);
            updateSize(v);
            return;
        }
        int gg = node[g].p;
        if (node[g].l == p)
        {
            if (node[p].l == v) // v-p-g
            {
                attachLeft(g, node[p].r);
                attachRight(p, g);
                attachLeft(p, node[v].r);
                attachRight(v, p);
            }
            else
            {
                attachLeft(g, node[v].r);
                attachRight(v, g);
                attachRight(p, node[v].l);
                attachLeft(v, p);
            }
        }
        else
        {
            if (node[p].r == v)
            {
                attachRight(g, node[p].l);
                attachLeft(p, g);
                attachRight(p, node[v].l);
                attachLeft(v, p);
            }
            else
            {
                attachRight(g, node[v].l);
                attachLeft(v, g);
                attachLeft(p, node[v].r);
                attachRight(v, p);
            }
        }
        if (!gg)
            node[v].p = 0, rt = v;
        else if (node[gg].l == g)
            attachLeft(gg, v);
        else
            attachRight(gg, v);
        updateSize(g);
        updateSize(p);
        updateSize(v);
    }
    return;
}
void insert(int op1, int op2)
{
    if (!rt)
    {
        rt = ++total;
        node[rt].val = op1;
        node[rt].size = 1;
        return;
    }
    if (op2 >= node[rt].size + 1)
    {
        int p = find(node[rt].size);
        splay(p);
        int v = ++total;
        node[v].val = op1;
        node[v].size = 1;
        attachRight(p, v);
        updateSize(v);
        splay(v);
        return;
    }
    else
    {
        int p = find(op2);
        splay(p);
        int v = ++total;
        node[v].val = op1;
        node[v].size = 1;
        attachLeft(v, node[p].l);
        attachLeft(p, v);
        updateSize(v);
        updateSize(p);
        splay(v);
        return;
    }
}
inline void swap_node(int op1, int op2)
{
    if (op1 == op2)
        return;
    int v = find(op1);
    splay(v);
    int u = find(op2);
    splay(u);
    node[v].val ^= node[u].val ^= node[v].val ^= node[u].val;
}
void flip(int op1, int op2)
{
    // flip the op1-th to op2-th node
    if (op1 == op2 % node[rt].size + 1) // flip the whole tree like 1-n , 2-n-1...
    {
        node[rt].flip_tag ^= 1;
        rotation -= (node[rt].size - op1 + 1) - (op2); // the rotation will be changed
        return;
    }
    if (op1 > op2)
    {
        flip(1, node[rt].size);
        int op1_ = node[rt].size - op1 + 2;
        int op2_ = node[rt].size - op2;
        op1_ %= node[rt].size;
        op2_ %= node[rt].size;
        if (op1_ == 0)
        {
            op1_ = node[rt].size;
        }
        if (op2_ == 0)
        {
            op2_ = node[rt].size;
        }
        flip(op1_, op2_);
        rotation -= (node[rt].size - op1 + 1) - (op2);
        return;
    }
    else
    {
        if (op1 == 1)
        {
            int v = find(op2 + 1);
            splay(v);
            node[node[v].l].flip_tag ^= 1;
            return;
        }
        else if (op2 == node[rt].size)
        {
            int v = find(op1 - 1);
            splay(v);
            node[node[v].r].flip_tag ^= 1;
            return;
        }
        else
        {
            int v = find(op1 - 1);
            int u = find(op2 + 1);
            splay(v);
            splay(u, v);
            node[node[u].l].flip_tag ^= 1;
            return;
        }
    }
}
void traversal(int v)
{
    if (!v)
        return;
    lazyDown(v);
    traversal(node[v].l);
    ans[cnt++] = node[v].val;
    traversal(node[v].r);
}
inline int pos_before_rotation(int pos) // pos from 1 to n
{
    if (rotation == 0)
        return pos;
    if (rotation > 0)
        rotation = rotation % node[rt].size;
    if (rotation < 0)
        rotation = -((-rotation) % node[rt].size);
    int curp = (pos - rotation + node[rt].size) % node[rt].size;
    return curp == 0 ? node[rt].size : curp;
}
int main()
{
#ifndef _OJ_
    freopen("dance.in", "r", stdin);
#endif
    scanf("%d%d", &n, &m);
    char cmd;
    int val, pos, pos_;
    for (int i = 0; i < m; i++)
    {
        scanf(" %c", &cmd);
        switch (cmd)
        {
        case 'I':
            scanf("%d%d", &val, &pos);
            pos_ = pos_before_rotation(pos + 1);
            insert(val, pos_);
            if (rotation > 0 && pos + 1 <= rotation)
                rotation++;
            if (rotation < 0 && pos + 1 >= (node[rt].size + rotation)) // because we already added 1 node, the size need -1
                rotation--;
            break;
        case 'S':
            scanf("%d%d", &pos, &pos_);
            swap_node(pos_before_rotation(pos + 1), pos_before_rotation(pos_ + 1));
            break;
        case 'R':
            scanf("%d", &val);
            val %= node[rt].size;
            rotation += val;
            break;
        case 'F':
            scanf("%d%d", &pos, &pos_);
            flip(pos_before_rotation(pos + 1), pos_before_rotation(pos_ + 1));
            break;
        default:
            break;
        }
    }
    // cnt = 0;
    traversal(rt);
    rotation = rotation > 0 ? (rotation % node[rt].size) : -((-rotation) % node[rt].size);
    for (int i = 0; i < cnt; i++)
        printf("%d ", ans[(-rotation + i + cnt) % cnt]);
    printf("\n");
    return 0;
}