#include <iostream>
#include <cassert>
#include <random>

class Stack {
private:
	int m_length; //capacity
	int* m_data;
	int m_top;    //the real size of stack
	double m_factor;

public:
	Stack(int length = 10, double factor = 1.5) {
		assert(length > 0 && "length will be more than 0");

		m_top = 0;
		m_length = length;
		m_factor = factor;
		m_data = new int[length] {};
	}

	~Stack() {
		delete[] m_data;
	}

	//конструктор перемещения (Move Constructor)
	Stack(Stack&& other) noexcept
		: m_length(other.m_length),
		m_top(other.m_top),
		m_factor(other.m_factor),
		m_data(other.m_data) //забираем указатель
	{
		other.m_data = nullptr;
		other.m_length = 0;
		other.m_top = 0;
		//для того, чтобы не вызывался декструтор для старого массива
		//но при этом память освобождена
	}

	//оператор присваивания перемещением
	Stack& operator=(Stack&& other) noexcept {
		if (this != &other) {
			delete[] m_data;
			m_data = other.m_data;
			m_length = other.m_length;
			m_top = other.m_top;
			m_factor = other.m_factor;

			other.m_data = nullptr;
			other.m_length = 0;
			other.m_top = 0;
		}
		return *this;
	}

	int getLength() const { return m_length; }
	int getTop() const { return m_top; }

	void resize_stack() {
		int new_length = static_cast<int>(m_length * m_factor) + 1;
		int* new_data = new int[new_length] {};
		for (int i{}; i < m_top; ++i) {
			new_data[i] = m_data[i];
		}
		delete[] m_data;
		m_data = new_data;
		m_length = new_length;
	}

	void push(int value) {
		if (m_top == m_length) {
			resize_stack();
		}
		m_data[m_top++] = value;
	}

	int pop() {
		assert(m_top > 0 && "the s is empty");
		return m_data[--m_top];
	}

	int top() const {
		assert(m_top > 0 && "the s is empty");
		return m_data[m_top - 1];
	}

	void clear_stack() {
		for (int i{}; i < m_top; ++i) m_data[i] = 0;
		m_top = 0;
	}

	void print_stack() const {
		for (int i = m_top - 1; i >= 0; --i) {
			std::cout << m_data[i] << " ";
		}
		std::cout << '\n';
	}

	bool is_empty() { return m_top == 0; }
};

int randint(int min = 1, int max = 100) {
	return min + rand() % (max - min + 1);
}

void fill_random(Stack& s, int top) {
	for (int i{}; i < top; ++i) {
		s.push(randint());
	}
}

int main() {
	srand(time(0));
	Stack s1; Stack s2;
	constexpr int top = 5;

	fill_random(s1, top);
	fill_random(s2, top);

	std::cout << "lenth of the s1: " << s1.getLength() << '\n';
	std::cout << "top of the s1: " << s1.getTop() << '\n';
	std::cout << "\nlenth of the s2: " << s2.getLength() << '\n';
	std::cout << "top of the s2: " << s2.getTop() << '\n';

	std::cout << "\nfirst stack:\n";
	s1.print_stack();

	std::cout << "\nsecond stack:\n";
	s2.print_stack();

	return 0;
}