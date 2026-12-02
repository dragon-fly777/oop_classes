#include <iostream>
#include <cassert>

class List {
private:
	struct Node {
		int value;
		Node* next;
		Node(int v, Node* n = nullptr) : value(v), next(n) {}

	};

	Node* m_top = nullptr;
	int m_size = 0;

public:
	List(){} //явно сгенерированный конструктор по умолчанию
	~List() { clear(); }

	List(const List&) = delete;
	List& operator=(const List&) = delete;

	void push(int value) {
		Node* nextNode = new Node{ value, m_top };
		m_top = nextNode;
		++m_size;
	}
	
	void pop() {
		if (m_top == nullptr) {
			std::cout << "list is empty\n";
			return;
		}
		Node* temp = m_top;
		m_top = m_top->next;
		delete temp;
		--m_size;
	}

	int peek() const {
		assert(m_top != nullptr && "list is empty");
		return m_top->value;
	}

	void clear() {
		while (m_top != nullptr) {
			Node* temp = m_top;
			m_top = m_top->next;
			delete temp;
		}
		m_size = 0;
	}
	
	void print() const {
		Node* temp = m_top;
		while (temp != nullptr) {
			std::cout << temp->value << " ";
			temp = temp->next;
		}
		std::cout << '\n';
	}

	bool is_empty() const { return m_top == nullptr; }
};

int main() {
	List s;

	s.push(1);
	s.push(2);
	s.push(3);
	s.print();

	s.pop();
	s.push(4);
	s.push(5);
	s.print();

	return 0;
}