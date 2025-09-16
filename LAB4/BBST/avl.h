#pragma once
#include "basic_tree.h"

namespace tree
{
    template <typename Key, typename Value>
    class AVLTree : public BasicTree<Key, Value>
    {
        using Node = TreeNode<Key, Value>;

    protected:
        inline int getBalanceFactor(Node *node)
        {
            if (node == nullptr)
                return 0;
            else
                return (node->left == nullptr ? -1 : node->left->height) - (node->right == nullptr ? -1 : node->right->height);
        }
        inline Node *leftRotate(Node *node)
        {
            Node *newRoot = node->right;
            Node *RLSubtree = newRoot->left;
            // attach newRoot to node's parent
            if (node->parent != nullptr)
            {
                if (node->parent->left == node)
                    node->parent->attachLeft(newRoot);
                else
                    node->parent->attachRight(newRoot);
            }
            else
            {
                this->root = newRoot;
                newRoot->parent = nullptr;
            }
            // reconstruct the nodes
            node->attachRight(RLSubtree);
            newRoot->attachLeft(node);
            node->updateHeightAndSize();
            newRoot->updateHeightAndSize();
            if (newRoot->parent != nullptr)
                newRoot->parent->updateHeightAndSize();
            return newRoot;
        }
        inline Node *rightRotate(Node *node)
        {
            Node *newRoot = node->left;
            Node *LRSubtree = newRoot->right;
            // attach newRoot to node's parent
            if (node->parent != nullptr)
            {
                if (node->parent->left == node)
                    node->parent->attachLeft(newRoot);
                else
                    node->parent->attachRight(newRoot);
            }
            else
            {
                this->root = newRoot;
                newRoot->parent = nullptr;
            }
            // reconstruct the nodes
            node->attachLeft(LRSubtree);
            newRoot->attachRight(node);
            node->updateHeightAndSize();
            newRoot->updateHeightAndSize();
            if (newRoot->parent != nullptr)
                newRoot->parent->updateHeightAndSize();
            return newRoot;
        }
        inline void rebalance(Node *node, bool recursive = false)
        {
            while (node != nullptr)
            {
                node->updateHeightAndSize();
                int balanceFactor = getBalanceFactor(node);
                if (balanceFactor > 1) // left higher
                {
                    if (getBalanceFactor(node->left) < 0) // left-right
                    {
                        node->left = leftRotate(node->left);
                    }
                    node = rightRotate(node);
                    if (!recursive)
                        break;
                }
                else if (balanceFactor < -1) // right higher
                {
                    if (getBalanceFactor(node->right) > 0) // right-left
                    {
                        node->right = rightRotate(node->right);
                    }
                    node = leftRotate(node);
                    if (!recursive)
                        break;
                }
                node = node->parent;
            }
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
        void insert(const Key &key, const Value &value) override
        {
            Value *val = search(key);
            if (val != nullptr)
            {
                return;
            }
            Node *node = new Node(key, value);
            if (this->root == nullptr)
            {
                this->root = node;
                return;
            }
            // insert at hit
            node->parent = this->hit;
            if (key < this->hit->key)
                this->hit->left = node;
            else
                this->hit->right = node;
            // rebalance
            rebalance(node->parent, false);
        }
        void remove(const Key &key) override
        {
            Value *val = search(key);
            if (val == nullptr)
            {
                return;
            }
            Node *node = this->hit;
            Node *parent = node->parent;
            if (node->left == nullptr && node->right == nullptr)
            { // Case1 Leaf Node
                if (parent == nullptr)
                {
                    this->root = nullptr;
                }
                else if (parent->left == node)
                    parent->left = nullptr;
                else
                    parent->right = nullptr;
                delete node;
                rebalance(parent, true);
            }
            else if (node->left == nullptr || node->right == nullptr)
            { // Case2 Node with one child
                Node *child = node->left == nullptr ? node->right : node->left;
                if (parent == nullptr)
                {
                    this->root = child;
                    child->parent = nullptr;
                }
                else if (parent->left == node)
                    parent->attachLeft(child);
                else
                    parent->attachRight(child);
                delete node;
                rebalance(parent, true);
            }
            else
            { // Case3 Node with two children
                Node *succ = node->successor();
                node->key = succ->key;
                node->val = succ->val;
                Node *succParent = succ->parent;
                if (succParent == node)
                    succParent->attachRight(succ->right);
                else
                    succParent->attachLeft(succ->right);
                delete succ;
                rebalance(succParent, true);
            }
        }
        Value *search(const Key &key) override
        {
            Node *cur = this->hit = this->root;
            while (cur != nullptr)
            {
                this->hit = cur;
                if (key == cur->key)
                {
                    return &cur->val;
                }
                if (key < cur->key)
                {
                    cur = cur->left;
                }
                else
                {
                    cur = cur->right;
                }
            }
            return nullptr;
        }
        Value *findRightBound(const Key &key)
        {
            Node *cur = this->root;
            Node *res = nullptr;
            while (cur != nullptr)
            {
                if (cur->key <= key)
                {
                    res = cur;
                    cur = cur->right;
                }
                else
                {
                    cur = cur->left;
                }
            }
            return res == nullptr ? nullptr : &res->val;
        }
        ~AVLTree()
        {
            clear(this->root);
        }
    };

} // namespace tree