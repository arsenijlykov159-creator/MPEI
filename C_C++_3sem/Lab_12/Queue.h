#if !defined(QUEUE_H)
#define QUEUE_H

#include <iostream>
#include <utility>
#include <cassert>
#include <optional>
#include <string>
#include <sstream>


template <typename T>
class Queue {
public:
	using Data = T*;
	using Size = std::size_t;

private:
	Data m_data{ nullptr };
	Size m_size{};
	Size m_capacity{};

	// выделение памяти в нужном количестве и копирвоание прошлых элементов
	constexpr void alloc(Size new_size, Size old_size = 0) {
		if (!(new_size > old_size)) return;

		auto* temp{ m_data };

		m_data = new (std::nothrow) T[new_size];
		assert(m_data);

		if (old_size == 0) {
			delete[] temp;
			return;
		}

		for (Size i{ 0 }; i < old_size; ++i) {
			m_data[i] = temp[i];
		}

		delete[] temp;
	}

	// удаление памяти
	constexpr void clear() {
		delete[] m_data;
		m_data = nullptr;
		m_size = 0;
		m_capacity = 0;
	}

public:

	Queue() = default;
	~Queue() { clear(); }

	Queue(const Queue& q);

	// присваивание копированием
	Queue& operator=(const Queue& q);


	explicit constexpr Queue(Size size);

	// добавление элемента в конец очереди
	constexpr Queue& enqueue(const T& value);

	// удаление элемента из начала очереди
	constexpr std::optional<T> dequeue();

	// проверка на пустоту
	constexpr bool isEmpty() const { return (m_size == 0); }

	// получение первого элемента очереди без его удаления
	constexpr std::optional<T> peek() const {
		if (isEmpty()) return {};
		else return *m_data;
	}

	// размер
	constexpr Size size() const { return m_size; }

	
	// ввод
	friend std::istream& operator>>(std::istream& in, Queue& q) {
		std::string stream{};
		std::getline(in >> std::ws, stream);
		std::stringstream ss{ stream };

		if (in) q.clear();
		else return in;

		T element{};
		while (ss >> element) {
			q.enqueue(element);
		}

		ss >> std::ws;
		if (!ss.eof()) {
			q.clear();
			in.setstate(std::ios_base::failbit);
			return in;
		}

		return in;
	}

	// вывод
	friend std::ostream& operator<<(std::ostream& out, const Queue& q) {
		if (q.isEmpty()) {
			out << "_____empty_____";
			return out;
		}

		for (Size i{ 0 }; i < q.m_size; ++i) {
			out << q.m_data[i] << ' ';
		}

		return out;
	}

};


template <typename T>
Queue<T>::Queue(const Queue<T>& q) {
	if (q.isEmpty()) return;

	if (q.m_size == 1) {
		enqueue(q.peek().value());
		return;
	}

	m_capacity = q.m_size;
	alloc(m_capacity);

	for (std::size_t i{ 0 }; i < q.m_size; ++i) {
		m_data[i] = q.m_data[i];
	}

	m_size = q.m_size;
}


template <typename T>
Queue<T>& Queue<T>::operator=(const Queue<T>& q) {
	if (this == &q) return *this;

	auto temp{ q };
	std::swap(m_data, temp.m_data);
	std::swap(m_size, temp.m_size);
	std::swap(m_capacity, temp.m_capacity);

	return *this;
}


template <typename T>
constexpr Queue<T>::Queue(Queue<T>::Size size) : m_size{ size }, m_capacity{ size } {
	alloc(m_capacity);

	for (std::size_t i{ 0 }; i < m_size; ++i) {
		m_data[i] = {};
	}
}


template <typename T>
constexpr Queue<T>& Queue<T>::enqueue(const T& value) {
	if (m_capacity == 0) {
		++m_capacity;
		alloc(m_capacity);
	}
	if (!(m_capacity >= m_size + 1)) {
		alloc(m_capacity * 2, m_size);
		m_capacity *= 2;
	}

	m_data[m_size] = value;
	++m_size;
	return *this;
}


template <typename T>
constexpr std::optional<T> Queue<T>::dequeue() {
	if (isEmpty()) return {};

	auto temp{ std::move(*m_data) };

	if (m_size == 1) {
		clear();
		return temp;
	}

	--m_size;
	for (Size i{ 0 }; i < m_size; ++i) {
		m_data[i] = std::move(m_data[i + 1]);
	}
	return temp;
}


#endif