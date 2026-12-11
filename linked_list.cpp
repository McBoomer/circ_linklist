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
		while (m_head != nullptr) {
			Node* temp = m_head;
			m_head = m_head->m_next;
			delete temp;
		}
	}

	// connection
	void makeCircle(Node* hd) {
		if (!hd) {
			return;
		}

		Node* curr = hd;
		while (curr->m_next != nullptr) {
			curr = curr->m_next;	
		}
		curr->m_next = hd;

	}

	void pushToFront(int value) {
		m_head = new Node(value, m_head);
	}

	void pushToBack(int value) {
		Node* lastNode = new Node(value, nullptr);
		if (m_head == nullptr) {
			m_head = lastNode;
			return;
		}
		Node* curr = m_head;
		while (curr->m_next != nullptr) {
			curr = curr->m_next;
		}
		curr->m_next = lastNode;
	}

	void addNode(int value) {
		if (m_head == nullptr || value <= m_head->m_value) {
			pushToFront(value);
			return;
		}
		Node* curr = m_head;
		while (curr->m_next != nullptr && curr->m_next->m_value < value) {
			curr = curr->m_next;
		}
		curr->m_next = new Node(value, curr->m_next);
	}

	void printList() const {
		Node* curr = m_head;
		while (curr != nullptr) {
			std::cout << curr->m_value << "\n";
			curr = curr->m_next;
		}
	}

	void removeNode(int value) {
		if (m_head == nullptr) return;

		if (m_head->m_value == value) {
			Node* toDelete = m_head;
			m_head = m_head->m_next;
			delete toDelete;
			return;
		}

		Node* curr = m_head;
		while (curr->m_next != nullptr && curr->m_next->m_value != value) {
			curr = curr->m_next;
		}

		if (curr->m_next != nullptr) {
			Node* toDelete = curr->m_next;
			curr->m_next = curr->m_next->m_next;
			delete toDelete;
		}
	}

	std::size_t findNodeCount(int value) const {
		std::size_t count = 0;
		Node* curr = m_head;
		while (curr != nullptr) {
			if (curr->m_value == value) {
				++count;
			}
			curr = curr->m_next;
		}
		return count;
	}


private:
	Node* m_head;
};

int main() {
	LinkedList ll;
	ll.addNode(1);
	ll.addNode(2);
	ll.addNode(3);
	ll.addNode(1);
	ll.addNode(1);
	ll.addNode(2);
	ll.addNode(3);
	ll.addNode(1);
	ll.addNode(1);
	ll.addNode(2);
	ll.addNode(3);
	ll.addNode(1);


	std::size_t x = ll.findNodeCount(1);
	std::cout << "Count of 1s: " << x << "\n---\n";
	ll.printList();
	return 0;
}


