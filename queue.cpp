#include <iostream>
#include <cassert>
#include <algorithm>

class Queue {
private:
	int m_size;
	int* m_data;
	int m_front;
	int m_back;
	int m_counter;

public:
	Queue(int size = 20)
		: m_size(size),
		m_data(new int [size] {}),
		m_front(0),
		m_back(0),
		m_counter(0) 
	{
		assert(size > 0 && "size will be more than 0");
	}

	~Queue() {
		delete[] m_data;
	}

	Queue(const Queue&) = delete;
	Queue& operator=(const Queue&) = delete;

	//конструтор перемещения
	Queue(Queue&& other) noexcept
		: m_size(other.m_size),
		m_data(other.m_data),
		m_front(other.m_front),
		m_back(other.m_back),
		m_counter(other.m_counter)
	{
		other.m_data = nullptr;
		other.m_size = 0;
		other.m_front = 0;
		other.m_back = 0;
		other.m_counter = 0;
	}

	//оператор присваивания перемещением
	Queue& operator=(Queue&& other) noexcept {
		if (this != &other) {
			delete[] m_data; //удаляется старый массив
			m_data = other.m_data;
			m_size = other.m_size;
			m_front = other.m_front;
			m_back = other.m_back;
			m_counter = other.m_counter;

			other.m_data = nullptr;
			other.m_size = 0;
			other.m_front = 0;
			other.m_back = 0;
			other.m_counter = 0;
		}
		return *this;
	}

	void push(int value) {
		assert(m_counter < m_size && "queue is full");
		m_data[m_back++] = value;
		m_back %= m_size;
		++m_counter;
	}

	void pop() {
		if (m_counter == 0) {
			std::cout << "queue is empty\n";
			return;
		}
		++m_front;
		--m_counter;
		m_front %= m_size;
	}

	int peek() const{
		assert(m_counter > 0 && "queue is empty");
		return m_data[m_front];
	}

	bool is_empty() const { return m_counter == 0; }

	void clear() { 
		std::fill(m_data, m_data + m_size, 0); 
		m_front = 0;
		m_back = 0;
		m_counter = 0;
	}

	void print() const {
		for (int i = m_front, j = 0; j < m_counter; ++j) {
			std::cout << m_data[i] << " ";
			i = (i + 1) % m_size;
		}
		std::cout << '\n';
	}
};

int main() {
	Queue q;

	q.push(1);
	q.push(2);
	q.push(3);
	q.print();

	q.pop();
	q.push(4);
	q.push(5);
	q.print();

	return 0;
}