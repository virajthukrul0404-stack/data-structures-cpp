#include <cassert>
#include <functional>
#include <iostream>
#include <list>
#include <string>
#include <utility>
#include <vector>

/**
 * HashTable: String-keyed hash map using separate chaining.
 */
template <typename V>
class HashTable {
private:
    std::vector<std::list<std::pair<std::string, V>>> buckets_;
    int size_;

    std::size_t bucketIndex(const std::string& key) const {
        return std::hash<std::string>{}(key) % buckets_.size();
    }

public:
    explicit HashTable(std::size_t bucketCount = 16)
        : buckets_(bucketCount > 0 ? bucketCount : 16), size_(0) {}

    void insert(const std::string& key, const V& value) {
        auto& chain = buckets_[bucketIndex(key)];
        for (auto& kv : chain) {
            if (kv.first == key) {
                kv.second = value;
                return;
            }
        }
        chain.emplace_back(key, value);
        ++size_;
    }

    bool find(const std::string& key, V& outValue) const {
        const auto& chain = buckets_[bucketIndex(key)];
        for (const auto& kv : chain) {
            if (kv.first == key) {
                outValue = kv.second;
                return true;
            }
        }
        return false;
    }

    bool remove(const std::string& key) {
        auto& chain = buckets_[bucketIndex(key)];
        for (auto it = chain.begin(); it != chain.end(); ++it) {
            if (it->first == key) {
                chain.erase(it);
                --size_;
                return true;
            }
        }
        return false;
    }

    int size() const { return size_; }
};

int main() {
    HashTable<int> ages(8);
    ages.insert("Alice", 24);
    ages.insert("Bob", 30);
    ages.insert("Bob", 31); // update existing key

    int age = 0;
    assert(ages.find("Bob", age) && age == 31);
    assert(ages.size() == 2);

    assert(ages.remove("Alice"));
    assert(!ages.find("Alice", age));
    assert(ages.size() == 1);

    std::cout << "HashTable test passed.\n";
    return 0;
}
