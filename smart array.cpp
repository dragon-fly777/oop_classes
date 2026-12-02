#include <iostream>
#include <cassert>
#include <random>

class SmartArray {
private:
	int m_length; //capacity
	int* m_data;
	int m_top;    //the real size of mass
	double m_factor;

public:
	SmartArray(int length = 10, double factor = 1.5) {
		assert(length > 0 && "length will be more than 0");

		m_top = 0;
		m_length = length;
		m_factor = factor;
		m_data = new int[length] {};
	}

	~SmartArray() {
		delete[] m_data;
	}

	//конструктор перемещения (Move Constructor)
	SmartArray(SmartArray&& other) noexcept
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
	SmartArray& operator=(SmartArray&& other) noexcept {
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

	void resize_mass() {
		int new_length = static_cast<int>(m_length * m_factor) + 1;
		int* new_data = new int[new_length] {};
		for (int i{}; i < m_top; ++i) {
			new_data[i] = m_data[i];
		}
		delete[] m_data;
		m_data = new_data;
		m_length = new_length;
	}

	void push_back(int value) {
		if (m_top == m_length) {
			resize_mass();
		}
		m_data[m_top++] = value;
	}

	int pop_back() {
		assert(m_top > 0 && "the arr is empty");
		return m_data[--m_top];
	}

	void setIndex(int index, int value) {
		if (index < 0 || index > m_top - 1) {
			std::cout << "index out of range\n";
			return;
		}
		m_data[index] = value;
	}

	int operator[](int index) const {
		assert((index >= 0 && index < m_top) && "index out of range");
		return m_data[index];
	}

	int& operator[](int index) {
		assert(index >= 0 && index < m_top && "index out of range");
		return m_data[index];
	}

	void insert(int index, int value) {
		if (index < 0 || index > m_top) {
			std::cout << "index out of range\n";
			return;
		}

		if (m_top == m_length) {
			resize_mass();
		}

		for (int i = m_top; i > index; --i) {
			m_data[i] = m_data[i - 1];
		}

		m_data[index] = value;
		++m_top;
	}

	void del(int index) {
		if (index < 0 || index > m_top - 1) {
			std::cout << "index out of range\n";
			return;
		}

		int temp = index;
		for (int i = index; i < m_top - 1; ++i) {
			m_data[i] = m_data[i + 1];
		}
		--m_top;
		m_data[m_top] = 0;
	}

	void clear_mass() {
		for (int i{}; i < m_top; ++i) m_data[i] = 0;
		m_top = 0;
	}

	void print_mass() const {
		for (int i{}; i < m_top; ++i) {
			std::cout << m_data[i] << " ";
		}
		std::cout << '\n';
	}
};

SmartArray operator+(const SmartArray& arr1, const SmartArray& arr2) {
	int top_arr1 = arr1.getTop();
	int top_arr2 = arr2.getTop();
	assert(top_arr1 == top_arr2 && "the arrays must be same size");

	SmartArray arr(top_arr1);
	for (int i{}; i < top_arr1; ++i) {
		arr.push_back(arr1[i] + arr2[i]);
	}
	return arr;
}

int randint(int min = 1, int max = 100) {
	return min + rand() % (max - min + 1);
}

void fill_random(SmartArray& arr, int top) {
	for (int i{}; i < top; ++i) {
		arr.push_back(randint());
	}
}

int main() {
	SmartArray arr1; SmartArray arr2;
	constexpr int top = 5;

	fill_random(arr1, top);
	fill_random(arr2, top);

	std::cout << "lenth of the arr1: " << arr1.getLength() << '\n';
	std::cout << "top of the arr1: " << arr1.getTop() << '\n';
	std::cout << "\nlenth of the arr2: " << arr2.getLength() << '\n';
	std::cout << "top of the arr2: " << arr2.getTop() << '\n';

	SmartArray arr = arr1 + arr2;
	std::cout << "\nfirst mass:\n";
	arr1.print_mass();

	std::cout << "\nsecond mass:\n";
	arr2.print_mass();

	std::cout << "\nsum:\n";
	arr.print_mass();

	return 0;
}