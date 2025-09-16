#pragma once
#include "basic_tree.h"

namespace tree
{
    template <typename Key, typename Value>
    class SplayTree : public BasicTree<Key, Value> // No need for height and size information.s
    {
        using Node = TreeNode<Key, Value>;

    protected:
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
            return newRoot;
        }
        inline void splay(Node *node, Node *target = nullptr) // splay the node to the target's child. if the target is nullptr, it means splay to root.
        {
            if (node == nullptr)
                return;
            while (node->parent != target) // when node is not the target's child
            {
                Node *parent = node->parent;
                Node *grandparent = parent->parent;
                if (grandparent == target) // single rotation
                {
                    if (node == parent->left) // Zig
                        rightRotate(parent);
                    else // Zag
                        leftRotate(parent);
                }
                else
                {
                    if (node == parent->left && parent == grandparent->left) // Zig-Zig
                    {
                        rightRotate(grandparent);
                        rightRotate(parent);
                    }
                    else if (node == parent->right && parent == grandparent->right) // Zag-Zag
                    {
                        leftRotate(grandparent);
                        leftRotate(parent);
                    }
                    else if (node == parent->right && parent == grandparent->left) // Zig-Zag
                    {
                        leftRotate(parent);
                        rightRotate(grandparent);
                    }
                    else // Zag-Zig
                    {
                        rightRotate(parent);
                        leftRotate(grandparent);
                    }
                }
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
            // insert at the root as search will splay the node(closest to key) to the root
            // and assure the key is between the root and its child
            if (this->root->key > key)
            {
                node->attachLeft(this->root->left);
                this->root->left = nullptr;
                node->attachRight(this->root);
                this->root = node;
            }
            else
            {
                node->attachRight(this->root->right);
                this->root->right = nullptr;
                node->attachLeft(this->root);
                this->root = node;
            }
        }
        void remove(const Key &key) override
        {
            Value *val = search(key);
            if (val == nullptr)
            {
                return;
            }
            // the node is at the root
            Node *node = this->root;
            if (node->right == nullptr) // RSubtree empty, LSubtree becomes the new root
            {
                this->root = node->left;
                if (this->root != nullptr)
                    this->root->parent = nullptr;
            }
            else
            {
                Node *newRoot = node->right;
                while (newRoot->left != nullptr)
                    newRoot = newRoot->left;     // find the leftmost node of RSubtree
                splay(newRoot, node);            // splay the leftmost node to the root of RSubtree
                newRoot->attachLeft(node->left); // assign the LSubtree to the left of the new root
                this->root = newRoot;
                newRoot->parent = nullptr;
            }
            delete node;
        }
        Value *search(const Key &key) override
        {
            Node *cur = this->hit = this->root;
            while (cur != nullptr)
            {
                this->hit = cur;
                if (key == cur->key)
                {
                    splay(cur);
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
            // didn't find the key, splay the last node
            splay(this->hit);
            return nullptr;
        }
        Value *findRightBound(const Key &key)
        {
            Node *cur = this->root;
            Node *res = nullptr;
            while (cur != nullptr)
            {
                this->hit = cur;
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
            splay(this->hit);
            return res == nullptr ? nullptr : &res->val;
        }
        ~SplayTree()
        {
            clear(this->root);
        }
    };
}