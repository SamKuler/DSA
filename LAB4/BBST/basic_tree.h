#pragma once

#include <cassert>
#include <ctime>

namespace tree
{
#define max(a, b) ((a) > (b) ? (a) : (b))
#define min(a, b) ((a) < (b) ? (a) : (b))

    template <typename Key, typename Value>
    class TreeNode
    {
    public:
        // basic part
        Key key;
        Value val;
        TreeNode<Key, Value> *left;
        TreeNode<Key, Value> *right;
        TreeNode<Key, Value> *parent;
        // extra attributes
        int height;
        int size;
        // RBTree part
        enum class Color
        {
            RED,
            BLACK
        };
        Color color;

        TreeNode(const Key &key, const Value &val)
            : key(key), val(val), left(nullptr), right(nullptr), parent(nullptr),
              height(0), size(1), color(Color::RED) {}
        TreeNode(const Key &key, const Value &val,
                 TreeNode<Key, Value> *left, TreeNode<Key, Value> *right, TreeNode<Key, Value> *parent)
            : key(key), val(val), left(left), right(right), parent(parent),
              height(0), size(1), color(Color::RED) {}

        inline void updateHeight()
        {
            int leftHeight = left == nullptr ? -1 : left->height;
            int rightHeight = right == nullptr ? -1 : right->height;
            height = 1 + max(leftHeight, rightHeight);
        }
        inline void updateSize()
        {
            int leftSize = left == nullptr ? 0 : left->size;
            int rightSize = right == nullptr ? 0 : right->size;
            size = 1 + leftSize + rightSize;
        }
        inline void updateHeightAndSize()
        {
            updateHeight();
            updateSize();
        }
        inline void updateHeightAndSizeAbove()
        {
            TreeNode<Key, Value> *node = parent;
            while (node != nullptr)
            {
                int psize = node->size;
                int pheight = node->height;
                node->updateHeightAndSize();
                if (psize == node->size && pheight == node->height)
                    break;
                node = node->parent;
            }
        }
        inline TreeNode<Key, Value> *successor()
        {
            TreeNode<Key, Value> *node = this;
            if (node->right != nullptr)
            {
                node = node->right;
                while (node->left != nullptr)
                    node = node->left;
            }
            else
            {
                while (node->parent != nullptr && node == node->parent->right)
                    node = node->parent;
                node = node->parent;
            }
            return node;
        }
        inline void attachLeft(TreeNode<Key, Value> *node)
        {
            left = node;
            if (node != nullptr)
                node->parent = this;
        }
        inline void attachRight(TreeNode<Key, Value> *node)
        {
            right = node;
            if (node != nullptr)
                node->parent = this;
        }
    };
    template <typename Key, typename Value>
    class BasicTree
    {
        using Node = TreeNode<Key, Value>;

    protected:
        Node *root;
        Node *hit;

    public:
        BasicTree() : root(nullptr) {}
        virtual ~BasicTree() = default;

        virtual int getSize() { return root->size; }
        virtual bool isEmpty() { return root == nullptr; }
        virtual void inorderTraversal(Node *node, void (*func)(Key, Value) = nullptr)
        {
            if (node == nullptr)
                return;
            inorderTraversal(node->left, func);
            if (func != nullptr)
                func(node->key, node->val);
            inorderTraversal(node->right, func);
        }
        virtual void inorderTraversal(void (*func)(Key, Value) = nullptr)
        {
            inorderTraversal(root, func);
        }
        virtual void preorderTraversal(Node *node, void (*func)(Key, Value) = nullptr)
        {
            if (node == nullptr)
                return;
            if (func != nullptr)
                func(node->key, node->val);
            preorderTraversal(node->left, func);
            preorderTraversal(node->right, func);
        }
        virtual void preorderTraversal(void (*func)(Key, Value) = nullptr)
        {
            preorderTraversal(root, func);
        }
        virtual void postorderTraversal(Node *node, void (*func)(Key, Value) = nullptr)
        {
            if (node == nullptr)
                return;
            postorderTraversal(node->left, func);
            postorderTraversal(node->right, func);
            if (func != nullptr)
                func(node->key, node->val);
        }
        virtual void postorderTraversal(void (*func)(Key, Value) = nullptr)
        {
            postorderTraversal(root, func);
        }

        virtual void postorderTraversal(Node *node, void (*func)(Node *) = nullptr)
        {
            if (node == nullptr)
                return;
            postorderTraversal(node->left, func);
            postorderTraversal(node->right, func);
            if (func != nullptr)
                func(node);
        }

        virtual Value *search(const Key &key) = 0;
        virtual void insert(const Key &key, const Value &val) = 0;
        virtual void remove(const Key &key) = 0;
        virtual Value *findRightBound(const Key &key) = 0;
    };
} // namespace tree
