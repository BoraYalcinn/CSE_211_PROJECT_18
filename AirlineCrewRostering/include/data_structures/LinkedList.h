#ifndef LINKEDLIST_H
#define LINKEDLIST_H

#include <iostream>

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;
    };
    Node* head;
    int size;

public:
    LinkedList();
    LinkedList(const LinkedList& other);  // Deep Copy
    ~LinkedList();
    LinkedList<T>& operator=(const LinkedList<T>& other);

    void pushFront(const T& data);
    void pushBack(const T& data);
    bool insert(int index, const T& data);
    bool remove(int index);
    T retrieve(int index) const;
    int getLength() const;
    bool isEmpty() const;
    Node* find(int index) const;
    void copy(LinkedList<T>& copy);
    bool search(T object);
};

// ---------------------------------------------------------
// Constructor
// ---------------------------------------------------------
template <typename T>
LinkedList<T>::LinkedList() : head(nullptr), size(0) {}

// ---------------------------------------------------------
// Copy Constructor
// ---------------------------------------------------------
template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other) : head(nullptr), size(0) {
    Node* current = other.head;
    while (current != nullptr) {
        pushBack(current->data);
        current = current->next;
    }
}

// ---------------------------------------------------------
// Destructor
// ---------------------------------------------------------
template <typename T>
LinkedList<T>::~LinkedList() {
    Node* current = head;
    while (current != nullptr) {
        Node* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    size = 0;
}

// ---------------------------------------------------------
// Assignment operator
// ---------------------------------------------------------
template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& other) {
    if (this != &other) {
        // Clear current list
        while (!isEmpty())
            remove(0);

        // Deep copy
        Node* current = other.head;
        while (current != nullptr) {
            pushBack(current->data);
            current = current->next;
        }
    }
    return *this;
}

// ---------------------------------------------------------
// pushFront
// ---------------------------------------------------------
template <typename T>
void LinkedList<T>::pushFront(const T& data) {
    Node* newNode = new Node{data, head};
    head = newNode;
    ++size;
}

// ---------------------------------------------------------
// pushBack
// ---------------------------------------------------------
template <typename T>
void LinkedList<T>::pushBack(const T& data) {
    Node* newNode = new Node{data, nullptr};
    if (isEmpty()) {
        head = newNode;
    } else {
        Node* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = newNode;
    }
    ++size;
}

// ---------------------------------------------------------
// insert
// ---------------------------------------------------------
template <typename T>
bool LinkedList<T>::insert(int index, const T& data) {
    if (index < 0 || index > size)
        return false;
    if (index == 0)
        return (pushFront(data), true);
    if (index == size)
        return (pushBack(data), true);

    Node* prev = find(index - 1);
    if (!prev)
        return false;
    Node* newNode = new Node{data, prev->next};
    prev->next = newNode;
    ++size;
    return true;
}

// ---------------------------------------------------------
// remove
// ---------------------------------------------------------
template <typename T>
bool LinkedList<T>::remove(int index) {
    if (index < 0 || index >= size)
        return false;

    Node* toDelete = nullptr;
    if (index == 0) {
        toDelete = head;
        head = head->next;
    } else {
        Node* prev = find(index - 1);
        if (!prev || !prev->next)
            return false;
        toDelete = prev->next;
        prev->next = toDelete->next;
    }
    delete toDelete;
    --size;
    return true;
}

// ---------------------------------------------------------
// retrieve
// ---------------------------------------------------------
template <typename T>
T LinkedList<T>::retrieve(int index) const {
    Node* node = find(index);
    if (!node)
        throw std::out_of_range("Index out of range");
    return node->data;
}

// ---------------------------------------------------------
// getLength
// ---------------------------------------------------------
template <typename T>
int LinkedList<T>::getLength() const {
    return size;
}

// ---------------------------------------------------------
// isEmpty
// ---------------------------------------------------------
template <typename T>
bool LinkedList<T>::isEmpty() const {
    return size == 0;
}

// ---------------------------------------------------------
// find
// ---------------------------------------------------------
template <typename T>
typename LinkedList<T>::Node* LinkedList<T>::find(int index) const {
    if (index < 0 || index >= size)
        return nullptr;
    Node* current = head;
    for (int i = 0; i < index; ++i)
        current = current->next;
    return current;
}

// ---------------------------------------------------------
// copy
// ---------------------------------------------------------
template <typename T>
void LinkedList<T>::copy(LinkedList<T>& copyList) {
    while (!copyList.isEmpty())
        copyList.remove(0);
    Node* current = head;
    while (current != nullptr) {
        copyList.pushBack(current->data);
        current = current->next;
    }
}

// ---------------------------------------------------------
// search
// ---------------------------------------------------------
template <typename T>
bool LinkedList<T>::search(T object) {
    Node* current = head;
    while (current != nullptr) {
        if (current->data == object)
            return true;
        current = current->next;
    }
    return false;
}

#endif  // LINKEDLIST_H
