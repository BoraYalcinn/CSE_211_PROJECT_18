//
// Created by Bora Yalçın on 12/13/2025.
//

#ifndef CSE_211_PROJECT_18_LINKEDLIST_H
#define CSE_211_PROJECT_18_LINKEDLIST_H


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
    LinkedList(const LinkedList& other); // Deep Copy
    ~LinkedList();

    void pushFront(const T& data);
    void pushBack(const T& data);
    bool insert(int index,const T& data);
    bool remove(int index);
    T retrieve(int index) const;
    int getLength() const;
    bool isEmpty() const;
    Node* find(int index) const;
};





#endif //CSE_211_PROJECT_18_LINKEDLIST_H