#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

/**
 * CircularQueue: Fixed-capacity First-In, First-Out (FIFO) ring buffer.
 */
template <typename T>
class CircularQueue {
private:
    std::vector<T> buffer_;
    int head_;
    int tail_;
    int count_;
    int capacity_;

public:
    explicit CircularQueue(int capacity)
        : buffer_(capacity > 0 ? capacity : 1),
          head_(0),
          tail_(0),
          count_(0),
          capacity_(capacity > 0 ? capacity : 1) {}

    bool isEmpty() const { return count_ == 0; }
    bool isFull() const { return count_ == capacity_; }
    int size() const { return count_; }

    void enqueue(const T& value) {
        if (isFull()) {
            throw std::overflow_error("Queue is full");
        }
        buffer_[tail_] = value;
        tail_ = (tail_ + 1) % capacity_;
        ++count_;
    }

    T dequeue() {
        if (isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }
        T val = buffer_[head_];
        head_ = (head_ + 1) % capacity_;
        --count_;
        return val;
    }

    const T& front() const {
        if (isEmpty()) {
            throw std::underflow_error("Queue is empty");
        }
        return buffer_[head_];
    }
};

int main() {
    CircularQueue<int> q(3);
    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);
    assert(q.isFull());

    assert(q.dequeue() == 1);
    assert(q.dequeue() == 2);

    q.enqueue(4); // wraps around circularly
    q.enqueue(5);
    assert(q.isFull());
    assert(q.front() == 3);
    assert(q.dequeue() == 3);
    assert(q.dequeue() == 4);
    assert(q.dequeue() == 5);
    assert(q.isEmpty());

    std::cout << "CircularQueue test passed.\n";
    return 0;
}
