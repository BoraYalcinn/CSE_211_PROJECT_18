//
// Created by Bora Yalçın on 12/13/2025.
//

#include "data_structures/DynamicMap.h"
#include <stdexcept>

// ---------------------------------------------------------
// Constructors
// ---------------------------------------------------------
template<typename K,typename V>
DynamicMap<K,V> :: DynamicMap() : entries(),size(0){}


// ---------------------------------------------------------
// Copy Constructor
// ---------------------------------------------------------
template<typename K,typename V>
DynamicMap<K,V> :: DynamicMap(const DynamicMap& other): entries(other.entries),size(other.size){}

// ---------------------------------------------------------
// Destructor
// ---------------------------------------------------------
template<typename K,typename V>
DynamicMap<K,V> :: ~DynamicMap() = default;

// ---------------------------------------------------------
// Put
// ---------------------------------------------------------
template<typename K,typename V>
void DynamicMap<K,V> :: put(const K& key, const V& value) {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == key) {
            entries[i].value = value;
            return;
        }
    }
    // Key yoksa yeni entry
    typename DynamicMap<K,V>::Entry newEntry;
    newEntry.key = key;
    newEntry.value = value;
    entries.add(newEntry);
    size++;
}

// ---------------------------------------------------------
// Remove
// ---------------------------------------------------------
template<typename K,typename V>
bool DynamicMap<K,V> :: remove(const K& key) {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == key) {
            for (int j = i; j < size-1; j++) {
                entries[j] = entries[j+1];
            }
            size--;
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------
// ContainsKey
// ---------------------------------------------------------
template<typename K,typename V>
bool DynamicMap<K,V> :: containsKey(const K& key) const {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == key) {
            return true;
        }
    }
    return false;
}

// ---------------------------------------------------------
// Get functions
// ---------------------------------------------------------
template<typename K, typename V>
V& DynamicMap<K,V>::get(const K& key) {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == key) {
            return entries[i].value;
        }
    }
    throw std::out_of_range("Key not found");
}

template<typename K, typename V>
const V& DynamicMap<K,V>::get(const K& key) const {
    for (int i = 0; i < size; i++) {
        if (entries[i].key == key) {
            return entries[i].value;
        }
    }
    throw std::out_of_range("Key not found");
}


// ---------------------------------------------------------
// isEmpty
// ---------------------------------------------------------
template<typename K, typename V>
bool DynamicMap<K,V>::isEmpty() const {
    return size == 0;
}

