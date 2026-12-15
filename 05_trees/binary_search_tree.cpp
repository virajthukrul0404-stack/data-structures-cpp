#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

/**
 * BinarySearchTree: Ordered binary tree supporting O(log n) average lookup/insert.
 */
class BinarySearchTree {
private:
    struct Node {
        int key;
        Node* left;
        Node* right;
        explicit Node(int k) : key(k), left(nullptr), right(nullptr) {}
    };

    Node* root_;

    Node* insertNode(Node* node, int key) {
        if (node == nullptr) return new Node(key);
        if (key < node->key) {
            node->left = insertNode(node->left, key);
        } else if (key > node->key) {
            node->right = insertNode(node->right, key);
        }
        return node;
    }

    bool searchNode(Node* node, int key) const {
        if (node == nullptr) return false;
        if (key == node->key) return true;
        return key < node->key ? searchNode(node->left, key)
                               : searchNode(node->right, key);
    }

    void inorderTraverse(Node* node, std::vector<int>& out) const {
        if (node == nullptr) return;
        inorderTraverse(node->left, out);
        out.push_back(node->key);
        inorderTraverse(node->right, out);
    }

    int computeHeight(Node* node) const {
        if (node == nullptr) return 0;
        return 1 + std::max(computeHeight(node->left), computeHeight(node->right));
    }

    void destroy(Node* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    BinarySearchTree() : root_(nullptr) {}
    ~BinarySearchTree() { destroy(root_); }

    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;

    void insert(int key) {
        root_ = insertNode(root_, key);
    }

    bool search(int key) const {
        return searchNode(root_, key);
    }

    std::vector<int> inorder() const {
        std::vector<int> result;
        inorderTraverse(root_, result);
        return result;
    }

    int height() const {
        return computeHeight(root_);
    }
};

int main() {
    BinarySearchTree bst;
    int values[] = {50, 30, 70, 20, 40, 60, 80};
    for (int v : values) {
        bst.insert(v);
    }

    assert(bst.search(40));
    assert(!bst.search(99));
    assert(bst.height() == 3);

    std::vector<int> sorted = bst.inorder();
    std::vector<int> expected = {20, 30, 40, 50, 60, 70, 80};
    assert(sorted == expected);

    std::cout << "BinarySearchTree inorder: ";
    for (int v : sorted) std::cout << v << " ";
    std::cout << "\n";
    return 0;
}
