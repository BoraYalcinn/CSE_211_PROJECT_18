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
LinkedList<T>::LinkedList() :size(0), head(nullptr) {}

// ---------------------------------------------------------
// Copy Constructor
// ---------------------------------------------------------
template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& other) {
    head = nullptr;
    size = 0;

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
// pushFront
// ---------------------------------------------------------
template <typename T>
void LinkedList<T>::pushFront(const T& data) {
    Node* newNode = new Node();
    newNode->data = data;
    newNode->next = head;
    head = newNode;

    size++;
}

// ---------------------------------------------------------
// pushBack
// ---------------------------------------------------------
template <typename T>
void LinkedList<T>::pushBack(const T& data) {
    Node* newNode = new Node;
    newNode->data = data;
    newNode->next = nullptr;
    if (isEmpty()) {
        head = newNode;
    }
    else {
        Node* current = head;
        while (current->next != nullptr)
            current = current->next;
        current->next = newNode;
    }
    size++;
}

// ---------------------------------------------------------
// insert
// ---------------------------------------------------------
template <typename T>
bool LinkedList<T>::insert(int index, const T& data) {
    if (index < 0 || index > size) return false;

    if (index == 0) {
        pushFront(data);
        return true;
    }
    if (index == size) {
        pushBack(data);
        return true;
    }

    Node* current = head;
    for (int i = 0; i < index - 1; i++)
        current = current->next;

    Node* newNode = new Node;;
    newNode->data = data;
    newNode->next = current->next;
    current->next = newNode;
    size++;
    return true;
}

// ---------------------------------------------------------
// remove
// ---------------------------------------------------------
template <typename T>
bool LinkedList<T>::remove(int index) {
    if (index < 0 || index >= size)
        return false;

    Node* cur;

    if (index == 0) {
        cur = head;
        head = head->next;
    }
    else {
        Node* prev = find(index - 1);
        if (!prev) return false;
        cur = prev->next;
        prev->next = cur->next;
    }
    delete cur;
    --size;
    return true;
}
// ---------------------------------------------------------
// retrieve
// ---------------------------------------------------------
template <typename T>
T LinkedList<T>::retrieve(int index) const {
    T result = find(index)->data;
    return result;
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
    if (index < 0 || index >= size) {
        return nullptr;
    }
    Node* current = head;
    for (int i = 0; i < index; i++) {
        current = current->next;
    }
    return current;
}





template <typename T>
void LinkedList<T>::copy(LinkedList<T>& fake) {
    while (fake.getLength() > 0) {
        fake.remove(0);
    }

    for (int k = 0; k < this->getLength(); k++) {
        fake.pushBack(this->retrieve(k));
    }



}


template <typename T>
bool LinkedList<T>::search(T object) {
    for (int i = 0; i < this->getLength(); i++) {
        if (this->retrieve(i) == object)return true;
    }
    return false;


}