//
// Created by Bora Yalçın on 12/13/2025.
//

#ifndef CSE_211_PROJECT_18_DYNAMICMAP_H
#define CSE_211_PROJECT_18_DYNAMICMAP_H

#include "DynamicArray.h"
#include "LinkedList.h"

template<typename K, typename V>
class DynamicMap {

private:
    struct Entry {
        K key;
        V value;
    };

    DynamicArray<Entry> entries;
    int size;

    int findKeyIndex(const K& key) const;

public:
    DynamicMap();
    DynamicMap(const DynamicMap& other);
    ~DynamicMap();

    void put(const K& key, const V& value);
    bool remove(const K& key);
    bool containsKey(const K& key) const;

    // get fonksiyonlarından bir tanesi okumak diğeri değiştirmek için
    V& get(const K& key);
    const V& get(const K& key) const;


    int getSize() const;
    bool isEmpty() const;

};

#endif //CSE_211_PROJECT_18_DYNAMICMAP_H