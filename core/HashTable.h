#ifndef HASHTABLE_H
#define HASHTABLE_H

#include "Models.h"
#include <string>
#include <utility>
#include <vector>

class HashTable{
private:
    std::vector<std::vector<std::pair<std::string, Patient*>>> buckets;
    int Size = 0;

    int hashFunction(const std::string& key) const{
        unsigned long long hash = 0;
        const unsigned long long base = 31;
        const unsigned long long bucketCount = buckets.size();

        for (char c : key){
            hash = (hash*base+static_cast<unsigned char>(c))%bucketCount;
        }
        return static_cast<int>(hash);
    }

public:
    explicit HashTable(int capacity = 10000){
        if (capacity <= 0) capacity = 1;
        buckets.resize(static_cast<std::size_t>(capacity));
    }

    int getSize() const{
        return Size;
    }

    int getBucketCount() const{
        return static_cast<int>(buckets.size());
    }

    double getLoadFactor() const{
        return static_cast<double>(Size)/buckets.size();
    }

    Patient* find(const std::string& key) const{
        if (key.empty() || buckets.empty()) return nullptr;

        int index = hashFunction(key);
        for (const auto& item : buckets[index]){
            if (item.first == key) return item.second;
        }
        return nullptr;
    }

    bool insert(const std::string& key, Patient* value){
        if (key.empty() || value == nullptr || buckets.empty()) return false;
        if (find(key) != nullptr) return false;

        int index = hashFunction(key);
        buckets[index].push_back({key, value});
        ++Size;

        if (getLoadFactor() > 0.75){
            resize(getBucketCount()*2);
        }
        return true;
    }

    bool erase(const std::string& key){
        if (key.empty() || buckets.empty()) return false;

        int index = hashFunction(key);
        auto& chain = buckets[index];

        for (std::size_t i = 0; i < chain.size(); ++i){
            if (chain[i].first == key) {
                // Xoa bang cach doi phan tu cuoi vao vi tri can xoa roi pop_back.
                chain[i] = chain.back();
                chain.pop_back();
                --Size;
                return true;
            }
        }
        return false;
    }

    void resize(int newCapacity) {
        if (newCapacity <= 0 || newCapacity < Size) return;

        std::vector<std::vector<std::pair<std::string, Patient*>>> oldBuckets;
        oldBuckets.swap(buckets);
        buckets.resize(static_cast<std::size_t>(newCapacity));
        Size = 0;

        for (const auto& chain : oldBuckets) {
            for (const auto& item : chain) {
                int newIndex = hashFunction(item.first);
                buckets[newIndex].push_back(item);
                ++Size;
            }
        }
    }
};

#endif
