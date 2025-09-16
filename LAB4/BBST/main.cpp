#include "basic_tree.h"
#include "splay.h"
#include "rbtree.h"
#include "avl.h"
#include <cstdio>
#include <string.h>

using namespace std;
using namespace tree;

void print_usage(const char *programName)
{
    printf("Usage: %s options\n", programName);
    printf("Options:\n");
    printf("  -splay            Using Splay Tree.\n");
    printf("  -avl              Using AVL Tree.\n");
    printf("  -rb               Using Red-Black Tree. (default)\n");
    return;
}

int main(int argc, char *argv[])
{
    if (argc > 2)
    {
        printf("Unkown command.\n");
        print_usage(argv[0]);
        return 1;
    }
    BasicTree<int, int> *tree;
    if (argc == 1)
        tree = new RBTree<int, int>;
    else
    {
        if (strcmp(argv[1], "-splay") == 0)
            tree = new SplayTree<int, int>;
        else if (strcmp(argv[1], "-avl") == 0)
            tree = new AVLTree<int, int>;
        else if (strcmp(argv[1], "-rb") == 0)
            tree = new RBTree<int, int>;
        else
        {
            printf("Unknown command.\n");
            print_usage(argv[0]);
        }
    }
    int n, key;
    char c;
    scanf("%d", &n);
    for (int i = 0; i < n; i++)
    {
        scanf(" %c %d", &c, &key);
        switch (c)
        {
        case 'A':
            tree->insert(key, key);
            break;
        case 'B':
            tree->remove(key);
            break;
        case 'C':
        {
            int *res = tree->findRightBound(key);
            printf("%d\n", res == nullptr ? -1 : *res);
            break;
        }
        default:
            assert(false);
            break;
        }
    }
    return 0;
}