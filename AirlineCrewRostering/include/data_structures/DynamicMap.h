#ifndef DYNAMICMAP_H
#define DYNAMICMAP_H

#include "DynamicArray.h"

template<typename K, typename V>
class DynamicMap {
private:
    struct Entry {
        K key;
        V value;
    };

    DynamicArray<Entry> entries;
    int size;

public:
    DynamicMap() : size(0) {}

    DynamicMap(const DynamicMap& other)
        : entries(other.entries), size(other.size) {}

    ~DynamicMap() = default;

    void put(const K& key, const V& value) {
        for (int i = 0; i < size; i++) {
            if (entries[i].key == key) {
                entries[i].value = value;
                return;
            }
        }
        Entry e{key, value};
        entries.add(e);
        size++;
    }

    bool remove(const K& key) {
        for (int i = 0; i < size; i++) {
            if (entries[i].key == key) {
                for (int j = i; j < size - 1; j++)
                    entries[j] = entries[j + 1];
                size--;
                return true;
            }
        }
        return false;
    }

    bool containsKey(const K& key) const {
        for (int i = 0; i < size; i++) {
            if (entries[i].key == key)
                return true;
        }
        return false;
    }

    V* get(const K& key) {
        for (int i = 0; i < size; i++)
            if (entries[i].key == key)
                return &entries[i].value;
        return nullptr;
    }

    const V* get(const K& key) const {
        for (int i = 0; i < size; i++)
            if (entries[i].key == key)
                return &entries[i].value;
        return nullptr;
    }

    int getSize() const { return size; }
    bool isEmpty() const { return size == 0; }
};

#endif
