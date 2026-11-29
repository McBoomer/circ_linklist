#include <iostream>

class Node {
	public:
		Node(int value, Node* next) {
			m_next = next;
			m_value = value;
		}

		int m_value;
		Node* m_next;
};

class LinkedList {
	public:
		LinkedList() {
			m_head = nullptr;

		}

		void pushToFront(int value) {
			Node* dummy = new Node(value, m_head);
			m_head = dummy;
				
		}

		void pushToBack(int value) {
			Node* prevLastNode = m_head;

			while (prevLastNode != nullptr) {
				prevLastNode = prevLastNode->m_next;
			}

			Node* lastNode = new Node(value, nullptr);
			prevLastNode->m_next = lastNode;

		}

		void addNode(int value) {
			if (m_head == nullptr) {
				pushToFront(value);
			} else if (value < m_head->m_value) {
				pushToFront(value);
			} else {
				Node* tempNode = m_head;
					while(tempNode->m_next != nullptr) {
						if (value > tempNode->m_value && value < tempNode->m_next->m_value)
							break;
						tempNode = tempNode->m_next;
					}

				Node* newNode = new Node(value, tempNode->m_next);
				tempNode->m_next = newNode;
			}
		}

		void printList() {
			Node* tempNode = m_head;
			while (tempNode != nullptr) {
				std::cout << tempNode->m_value << "\n";
				tempNode = tempNode->m_next;
			}
		}

		void removeNode(int value) {
			Node* tempNode = m_head;
			if (tempNode->m_value == value) {
				m_head = m_head->m_next;
			}

			while (tempNode != nullptr) {
				if (tempNode->m_next != nullptr && tempNode->m_next->m_value == value)
					break;

				tempNode = tempNode->m_next;
			}

			if (tempNode != nullptr) {
				tempNode->m_next = tempNode->m_next->m_next;
			}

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

	ll.removeNode(1);

	ll.printList();

	return 0;
}
