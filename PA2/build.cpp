#include <iostream>
#include <cstdio>
#include <csignal>
#include <cassert>
using namespace std;

class tree_node
{
public:
    static int counter;
    int index;
    int height;
    int size;
    int childnum;
    tree_node *parent;
    tree_node *last_child; // always point to the last sibling,stored by parent
    tree_node *first_child;
    tree_node *prev_sibling;
    tree_node *next_sibling;

public:
    tree_node(int h = 0, int s = 0, int c = 0,
              tree_node *p = nullptr, tree_node *f = nullptr, tree_node *last = nullptr,
              tree_node *prev = nullptr, tree_node *next = nullptr)
        : height(h), size(s), childnum(c),
          parent(p), first_child(f), last_child(last),
          prev_sibling(prev), next_sibling(next)
    {
        index = counter++;
    }
    ~tree_node() {}

    void insert_child(tree_node *child) // insert child to the last
    {
        if (first_child == nullptr) // without any child
        {
            first_child = child;
            last_child = child;
            child->parent = this;
            child->prev_sibling = nullptr;
            child->next_sibling = nullptr;
        }
        else // with child
        {
            child->parent = this;
            child->prev_sibling = last_child;
            last_child->next_sibling = child;
            last_child = child;
            child->next_sibling = nullptr;
        }
        childnum++;
    }

    void remove_child(tree_node *child)
    {
        if (child == first_child)
        {
            first_child = child->next_sibling;
            if (child->next_sibling != nullptr)
            {
                child->next_sibling->prev_sibling = nullptr;
            }
        }
        if (child == last_child)
        {
            last_child = child->prev_sibling;
            if (child->prev_sibling != nullptr)
            {
                child->prev_sibling->next_sibling = nullptr;
            }
        }
        if (child->prev_sibling != nullptr && child->next_sibling != nullptr)
        {
            child->prev_sibling->next_sibling = child->next_sibling;
            child->next_sibling->prev_sibling = child->prev_sibling;
        }
        child->parent = nullptr;
        child->prev_sibling = nullptr;
        child->next_sibling = nullptr;
        childnum--;
    }
    friend tree_node *get_node_by_path();
};
int tree_node::counter = 0;
void move(); // move operation
tree_node *get_node_by_path();
void initial_info(tree_node *); // update tree height and size from up to down
void updateSize(tree_node *, int);
void updateHeight(tree_node *, int, bool); // bool 1 for add, 0 for minus
int n, m;
tree_node *root;
int main()
{
#ifndef _OJ_
    freopen("build_input.txt", "r", stdin);
#endif
    scanf("%d %d", &n, &m);
    tree_node *nodes = new tree_node[n + 1];
    for (int i = 1; i <= n; i++)
    {
        int cnt;
        scanf("%d", &cnt);
        for (int j = 0; j < cnt; j++)
        {
            int x;
            scanf("%d", &x);
            nodes[i].insert_child(&nodes[x]);
        }
    }
    root = &nodes[1];
    while (root->parent != nullptr)
    {
        root = root->parent;
    }
    initial_info(root); // update tree height and size from up to down
    for (int i = 0; i < m; i++)
    {
        int op;
        scanf("%d", &op);
        switch (op)
        {
        case 0:
        { // s d k
            move();
            break;
        }
        case 1:
        { // query height
            tree_node *v = get_node_by_path();
            printf("%d\n", v->height);
            break;
        }
        case 2:
        { // query size
            tree_node *v = get_node_by_path();
            printf("%d\n", v->size);
            break;
        }
        default:
            break;
        }
    }
    delete[] nodes;
    return 0;
}

void move()
{
    tree_node *s = get_node_by_path();
    tree_node *sp = s->parent; // remove s from sp, as declared in the problem
    sp->remove_child(s);
    tree_node *d = get_node_by_path();
    int k;
    scanf("%d", &k);
    if (sp != d)
    {
        updateSize(sp, -s->size);
        updateSize(d, s->size);
        updateHeight(sp, s->height, false);
        updateHeight(d, s->height, true);
    }
    s->parent = d;

    // insert s to d's kth child
    tree_node *child = d->first_child;
    if (k >= d->childnum) // insert to the last
    {
        d->insert_child(s);
    }
    else
    {
        for (int j = 0; j < k; j++)
        {
            child = child->next_sibling;
        } // insert s before child
        s->prev_sibling = child->prev_sibling;
        s->next_sibling = child;
        if (child->prev_sibling != nullptr)
        {
            child->prev_sibling->next_sibling = s;
        }
        child->prev_sibling = s;
        if (child == d->first_child)
        {
            d->first_child = s;
        }
        d->childnum++;
    }
}

tree_node *get_node_by_path()
{
    int pathlen;
    scanf("%d", &pathlen);
    tree_node *v = root;
    int *x = new int[pathlen];
    for (int i = 0; i < pathlen; i++)
    {
        scanf("%d", &x[i]);
    }
    for (int i = 0; i < pathlen; i++)
    {
        if (x[i] >= v->childnum) // if the path is invalid, return the last node
        {
            break;
        }
        else
        {
            v = v->first_child;
            for (int j = 0; j < x[i]; j++)
            {
                v = v->next_sibling;
            }
        }
    }
    delete[] x;
    return v;
}

void initial_info(tree_node *v)
{
    v->height = 0;
    v->size = 1;
    for (tree_node *child = v->first_child; child != nullptr; child = child->next_sibling)
    {
        initial_info(child);
        v->size += child->size;
        if (child->height + 1 > v->height)
        {
            v->height = child->height + 1;
        }
    }
}

void updateSize(tree_node *v, int k)
{
    while (v != nullptr)
    {
        v->size += k;
        v = v->parent;
    }
}

void updateHeight(tree_node *v, int k, bool isAdd) // k is the height of the subtree
{
    if (v == nullptr)
    {
        return;
    }
    if (isAdd)
    {
        if (v->height < k + 1)
        {
            v->height = k + 1;
            updateHeight(v->parent, k + 1, isAdd);
        }
        return;
    }
    // minus
    if (v->height == k + 1)
    {
        int new_max = 0;
        for (tree_node *child = v->first_child; child != nullptr; child = child->next_sibling)
        {
            if (child->height + 1 > new_max)
            {
                new_max = child->height + 1;
            }
        }
        if (new_max != v->height) // if we get a new max height, means we need to update the parent's height
        {
            v->height = new_max;
            updateHeight(v->parent, k + 1, isAdd);
        }
    }
    return;
}