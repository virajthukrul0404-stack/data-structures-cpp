#include <cassert>
#include <iostream>

/**
 * SinglyLinkedList: Node-based linear data structure with O(1) front insertion.
 */
template <typename T>
class SinglyLinkedList {
private:
    struct Node {
        T data;
        Node* next;
        explicit Node(const T& val) : data(val), next(nullptr) {}
    };

    Node* head_;
    int size_;

public:
    SinglyLinkedList() : head_(nullptr), size_(0) {}

    ~SinglyLinkedList() {
        while (head_ != nullptr) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
        }
    }

    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    int size() const { return size_; }
    bool empty() const { return size_ == 0; }

    void pushFront(const T& value) {
        Node* node = new Node(value);
        node->next = head_;
        head_ = node;
        ++size_;
    }

    void pushBack(const T& value) {
        Node* node = new Node(value);
        if (head_ == nullptr) {
            head_ = node;
        } else {
            Node* curr = head_;
            while (curr->next != nullptr) {
                curr = curr->next;
            }
            curr->next = node;
        }
        ++size_;
    }

    bool search(const T& value) const {
        Node* curr = head_;
        while (curr != nullptr) {
            if (curr->data == value) return true;
            curr = curr->next;
        }
        return false;
    }

    bool removeValue(const T& value) {
        if (head_ == nullptr) return false;
        if (head_->data == value) {
            Node* temp = head_;
            head_ = head_->next;
            delete temp;
            --size_;
            return true;
        }
        Node* curr = head_;
        while (curr->next != nullptr && curr->next->data != value) {
            curr = curr->next;
        }
        if (curr->next == nullptr) return false;

        Node* target = curr->next;
        curr->next = target->next;
        delete target;
        --size_;
        return true;
    }

    void reverse() {
        Node* prev = nullptr;
        Node* curr = head_;
        while (curr != nullptr) {
            Node* nextNode = curr->next;
            curr->next = prev;
            prev = curr;
            curr = nextNode;
        }
        head_ = prev;
    }

    T front() const {
        assert(head_ != nullptr);
        return head_->data;
    }

    void print() const {
        Node* curr = head_;
        while (curr != nullptr) {
            std::cout << curr->data << " -> ";
            curr = curr->next;
        }
        std::cout << "NULL\n";
    }
};

int main() {
    SinglyLinkedList<int> list;
    list.pushBack(10);
    list.pushBack(20);
    list.pushFront(5);
    list.pushBack(30);

    assert(list.size() == 4);
    assert(list.search(20));
    assert(list.removeValue(20));
    assert(!list.search(20));
    assert(list.size() == 3);

    list.reverse(); // 30 -> 10 -> 5
    assert(list.front() == 30);

    std::cout << "SinglyLinkedList test passed: ";
    list.print();
    return 0;
}
