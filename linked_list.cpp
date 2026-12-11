#include <cstddef>
#include <iostream>

class Node {
public:
    Node(int value, Node* next) : m_value(value), m_next(next) {}
    int m_value;
    Node* m_next;
};

class LinkedList {
public:
    LinkedList() : m_head(nullptr) {}

    ~LinkedList() {
        if (m_head == nullptr) return;
        Node* curr = m_head->m_next;
        while (curr != nullptr && curr != m_head) {
            Node* temp = curr;
            curr = curr->m_next;
            delete temp;
        }
        delete m_head;
        m_head = nullptr;
    }
    // make circlular   .
    void makeCircle() {
        if (!m_head) return;
        Node* curr = m_head;
        while (curr->m_next != nullptr && curr->m_next != m_head) {
            curr = curr->m_next;
        }
        curr->m_next = m_head;
    }

    void pushToFront(int value) {
        if (m_head == nullptr) {
            m_head = new Node(value, nullptr);
            return;
        }

        Node* curr = m_head;
        while (curr->m_next != nullptr && curr->m_next != m_head) {
            curr = curr->m_next;
        }

        bool isCircular = (curr->m_next == m_head);
        m_head = new Node(value, m_head);

        if (isCircular) {
            curr->m_next = m_head;
        }
    }

    void pushToBack(int value) {
        Node* lastNode = new Node(value, nullptr);
        if (m_head == nullptr) {
            m_head = lastNode;
            return;
        }
        Node* curr = m_head;
        while (curr->m_next != nullptr && curr->m_next != m_head) {
            curr = curr->m_next;
        }
        lastNode->m_next = curr->m_next;
        curr->m_next = lastNode;
    }

    void addNode(int value) {
        if (m_head == nullptr || value <= m_head->m_value) {
            pushToFront(value);
            return;
        }
        Node* curr = m_head;
        while (curr->m_next != nullptr && curr->m_next != m_head && curr->m_next->m_value < value) {
            curr = curr->m_next;
        }
        curr->m_next = new Node(value, curr->m_next);
    }

    void printList() const {
        if (m_head == nullptr) return;
        Node* curr = m_head;
        do {
            std::cout << curr->m_value << "\n";
            curr = curr->m_next;
        } while (curr != nullptr && curr != m_head);
    }

    std::size_t findNodeCount(int value) const {
        if (m_head == nullptr) return 0;
        std::size_t count = 0;
        Node* curr = m_head;
        do {
            if (curr->m_value == value) {
                ++count;
            }
            curr = curr->m_next;
        } while (curr != nullptr && curr != m_head);
        return count;
    }

private:
    Node* m_head;
};
