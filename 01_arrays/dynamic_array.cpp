#include <cassert>
#include <iostream>
#include <stdexcept>

/**
 * DynamicArray: A resizable array implementation (similar to std::vector).
 */
template <typename T>
class DynamicArray {
private:
    T* data_;
    int size_;
    int capacity_;

    void resize(int newCapacity) {
        T* next = new T[newCapacity];
        for (int i = 0; i < size_; ++i) {
            next[i] = data_[i];
        }
        delete[] data_;
        data_ = next;
        capacity_ = newCapacity;
    }

public:
    explicit DynamicArray(int initialCapacity = 4)
        : data_(new T[initialCapacity > 0 ? initialCapacity : 4]),
          size_(0),
          capacity_(initialCapacity > 0 ? initialCapacity : 4) {}

    ~DynamicArray() {
        delete[] data_;
    }

    DynamicArray(const DynamicArray&) = delete;
    DynamicArray& operator=(const DynamicArray&) = delete;

    int size() const { return size_; }
    int capacity() const { return capacity_; }
    bool empty() const { return size_ == 0; }

    void pushBack(const T& value) {
        if (size_ == capacity_) {
            resize(capacity_ * 2);
        }
        data_[size_++] = value;
    }

    void popBack() {
        if (empty()) {
            throw std::out_of_range("DynamicArray is empty");
        }
        --size_;
    }

    void insertAt(int index, const T& value) {
        if (index < 0 || index > size_) {
            throw std::out_of_range("Index out of range");
        }
        if (size_ == capacity_) {
            resize(capacity_ * 2);
        }
        for (int i = size_; i > index; --i) {
            data_[i] = data_[i - 1];
        }
        data_[index] = value;
        ++size_;
    }

    void removeAt(int index) {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        for (int i = index; i < size_ - 1; ++i) {
            data_[i] = data_[i + 1];
        }
        --size_;
    }

    const T& get(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        return data_[index];
    }

    void set(int index, const T& value) {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("Index out of range");
        }
        data_[index] = value;
    }

    void print() const {
        std::cout << "[";
        for (int i = 0; i < size_; ++i) {
            std::cout << data_[i] << (i + 1 < size_ ? ", " : "");
        }
        std::cout << "]\n";
    }
};

int main() {
    DynamicArray<int> arr(2);
    arr.pushBack(10);
    arr.pushBack(20);
    arr.pushBack(30); // triggers resize
    arr.insertAt(1, 15);
    arr.removeAt(2);  // removes 20

    assert(arr.size() == 3);
    assert(arr.capacity() >= 4);
    assert(arr.get(0) == 10);
    assert(arr.get(1) == 15);
    assert(arr.get(2) == 30);

    arr.popBack();
    assert(arr.size() == 2);

    std::cout << "DynamicArray test passed: ";
    arr.print();
    return 0;
}
