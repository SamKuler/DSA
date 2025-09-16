#pragma once
#include "basic_tree.h"

namespace tree
{
    template <typename Key, typename Value>
    class RBTree : public BasicTree<Key, Value>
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
        inline void doubleRedSolve(Node *node)
        {
            while (node != this->root && node->parent->color == Node::Color::RED)
            {
                Node *parent = node->parent;
                Node *grandparent = parent->parent;
                if (parent == grandparent->left)
                {
                    Node *uncle = grandparent->right;
                    if (uncle != nullptr && uncle->color == Node::Color::RED) // uncle is red
                    {
                        parent->color = Node::Color::BLACK;
                        uncle->color = Node::Color::BLACK;
                        grandparent->color = Node::Color::RED;
                        node = grandparent;
                    }
                    else
                    {
                        // uncle is black
                        if (node == parent->right)
                        {
                            leftRotate(parent);
                            parent = node;
                        }
                        // making p be new black, x,g be new red
                        parent->color = Node::Color::BLACK;
                        grandparent->color = Node::Color::RED;
                        rightRotate(grandparent);
                        break;
                    }
                }
                else // parent == grandparent->right
                {
                    Node *uncle = grandparent->left;
                    if (uncle != nullptr && uncle->color == Node::Color::RED) // uncle is red
                    {
                        parent->color = Node::Color::BLACK;
                        uncle->color = Node::Color::BLACK;
                        grandparent->color = Node::Color::RED;
                        node = grandparent;
                    }
                    else
                    {
                        // uncle is black
                        if (node == parent->left)
                        {
                            rightRotate(parent);
                            parent = node;
                        }
                        // making p be new black, x,g be new red
                        parent->color = Node::Color::BLACK;
                        grandparent->color = Node::Color::RED;
                        leftRotate(grandparent);
                        break;
                    }
                }
            }
            this->root->color = Node::Color::BLACK;
        }
        inline void doubleBlackSolve(Node *node)
        {
            while (node != this->root && (node == nullptr || node->color == Node::Color::BLACK))
            {
                Node *parent = node->parent;
                if (node == parent->right)
                {
                    Node *sib = parent->left;
                    if (sib->color == Node::Color::RED)
                    {
                        // sib is red, convert it to other cases.
                        sib->color = Node::Color::BLACK;
                        parent->color = Node::Color::RED;
                        rightRotate(parent);
                        sib = parent->left; // now sib is black
                    }
                    if ((sib->left == nullptr || sib->left->color == Node::Color::BLACK) &&
                        (sib->right == nullptr || sib->right->color == Node::Color::BLACK)) // All children are black
                    {
                        sib->color = Node::Color::RED;
                        node = parent; // parent is black, then remain the same, keep going. parent is red, end the loop, turn p to black, and finish.
                    }
                    else
                    {
                        // sib has one red child
                        if (sib->left == nullptr || sib->left->color == Node::Color::BLACK)
                        {
                            // left child is black, so the right child is red
                            sib->right->color = Node::Color::BLACK;
                            sib->color = Node::Color::RED;
                            leftRotate(sib);
                            sib = parent->left; // doesn't change the parent->left black height.
                        } // uniform the color sequence.
                        // now sib->left is red
                        sib->color = parent->color;
                        parent->color = Node::Color::BLACK;    // using parent to compensate the removal
                        sib->left->color = Node::Color::BLACK; // using red to compensate the parent.
                        rightRotate(parent);
                        node = this->root; // end the loop
                    }
                }
                else // node == parent->left
                {
                    Node *sib = parent->right;
                    if (sib->color == Node::Color::RED)
                    {
                        sib->color = Node::Color::BLACK;
                        parent->color = Node::Color::RED;
                        leftRotate(parent);
                        sib = parent->right;
                    }
                    if ((sib->left == nullptr || sib->left->color == Node::Color::BLACK) &&
                        (sib->right == nullptr || sib->right->color == Node::Color::BLACK))
                    {
                        // all children are black.
                        sib->color = Node::Color::RED; // balance p's children's black height, but p's black height are not blanced. keep going.
                        node = parent;                 // now parent's problem needs to be solved. if it is black, turn to other cases. if it is red, turn black and problem solved.
                    }
                    else
                    {
                        // one of sib's children are red.
                        if (sib->right == nullptr || sib->right->color == Node::Color::BLACK)
                        {
                            // right is black. left is red.
                            sib->color = Node::Color::RED;
                            sib->left->color = Node::Color::BLACK;
                            rightRotate(sib);
                            sib = parent->right;
                        }
                        // now right is red, left is black.
                        sib->color = parent->color;
                        parent->color = Node::Color::BLACK;
                        sib->right->color = Node::Color::BLACK;
                        leftRotate(parent);
                        node = this->root;
                    }
                }
            }
            // node is red. turns to black. happens when s is black and have 2 black children, p is red. and x is black, r is red, turn r to black.
            if (node != nullptr)
                node->color = Node::Color::BLACK;
        }
        bool validateRBTree() const
        {
            if (this->root == nullptr)
            {
                return true;
            }

            if (this->root->color != Node::Color::BLACK)
            {
                return false;
            }

            int blackHeight = 0;
            return validateNode(this->root, blackHeight);
        }
        bool validateNode(const Node *node, int &blackHeight) const
        {
            if (node == nullptr)
            {
                blackHeight = 1;
                return true;
            }

            if (node->color != Node::Color::RED && node->color != Node::Color::BLACK)
            {
                return false;
            }

            if (node->color == Node::Color::RED)
            {
                if ((node->left != nullptr && node->left->color == Node::Color::RED) ||
                    (node->right != nullptr && node->right->color == Node::Color::RED))
                {
                    return false;
                }
            }

            int leftBlackHeight = 0, rightBlackHeight = 0;
            if (!validateNode(node->left, leftBlackHeight) ||
                !validateNode(node->right, rightBlackHeight))
            {
                return false;
            }

            if (leftBlackHeight != rightBlackHeight)
            {
                return false;
            }

            blackHeight = leftBlackHeight + (node->color == Node::Color::BLACK ? 1 : 0);
            return true;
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
                return;

            Node *node = new Node(key, value);
            node->color = Node::Color::RED;

            // Case 1. insert at root
            if (this->root == nullptr)
            {
                this->root = node;
                node->color = Node::Color::BLACK;
                return;
            }
            // Case 2. insert at other pos
            if (key < this->hit->key)
                this->hit->attachLeft(node);
            else
                this->hit->attachRight(node);
            doubleRedSolve(node);
        }
        void remove(const Key &key) override
        {
            Value *val = search(key);
            if (val == nullptr)
                return;

            Node *toRemove = this->hit;
            Node *replacement = nullptr;

            if (toRemove->left != nullptr && toRemove->right != nullptr)
            {
                Node *succ = toRemove->successor();
                toRemove->key = succ->key;
                toRemove->val = succ->val;
                toRemove = succ;
            } // ensure the node to remove has no more than 1 child.
            // x/r
            replacement = toRemove->left == nullptr ? toRemove->right : toRemove->left;
            if (replacement != nullptr)
            {
                if (toRemove->parent == nullptr)
                    this->root = replacement, replacement->parent = nullptr;
                else if (toRemove->parent->left == toRemove)
                    toRemove->parent->attachLeft(replacement);
                else
                    toRemove->parent->attachRight(replacement);

                if (toRemove->color == Node::Color::BLACK) // if x is black, the blackHeight might be changed.
                    doubleBlackSolve(replacement);

                delete toRemove;
            }
            else /*no children*/
            {
                if (toRemove->parent == nullptr) // root itself
                {
                    this->root = nullptr;
                    delete toRemove;
                }
                else // leaf node
                {
                    if (toRemove->color == Node::Color::BLACK) // if x is black, the blackHeight might be changed.
                        doubleBlackSolve(toRemove);
                    if (toRemove->parent->left == toRemove) // remove x from its parent
                        toRemove->parent->left = nullptr;
                    else
                        toRemove->parent->right = nullptr;

                    delete toRemove;
                }
            }
        }
        Value *search(const Key &key) override
        {
            Node *node = this->hit = this->root;
            while (node != nullptr)
            {
                this->hit = node;
                if (key == node->key)
                {
                    return &node->val;
                }
                if (key < node->key)
                {
                    node = node->left;
                }
                else
                {
                    node = node->right;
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
        ~RBTree()
        {
            clear(this->root);
        }
    };
}