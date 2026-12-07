#if !defined(MATRIX_H)
#define MATRIX_H

#include <iostream>
#include <cassert>
#include <algorithm>
#include <utility>
#include <numeric>
#include "OutOfRange.h"
#include "WrongSize.h"



class Matrix {
public:
	using Size = std::size_t;
	using Data = int*;

private:
	Data m_data{};
	Size m_rows{};
	Size m_columns{};
	Size m_capacity{};

	Matrix negative() const {
		assert(m_data);

		Matrix result{ m_rows, m_columns };
		for (Size i{ 0 }; i < m_rows * m_columns; ++i) {
			result.m_data[i] = -1 * m_data[i];
		}

		return result;
	}

	void clear() {
		delete[] m_data;
		m_data = nullptr;
		m_rows = 0;
		m_columns = 0;
		m_capacity = 0;
	}

public:

	explicit Matrix(Size rows = 0, Size columns = 0);

	Matrix(const Matrix& matrix, int value = 0);

	Matrix(Matrix&& other_data) noexcept;

	explicit Matrix(int value);

	explicit operator double() const;

	friend std::istream& operator>>(std::istream& in, Matrix& matrix);

	friend std::ostream& operator<<(std::ostream& out, const Matrix& matrix);

	~Matrix();



	
	Matrix& operator=(const Matrix& m);

	Matrix& operator=(Matrix&& m) noexcept;

	friend bool operator==(const Matrix& m1, const Matrix& m2);


	const int& operator[](Size row, Size column) const {
		if (!(row < m_rows)) throw OutOfRange{ "Matrix::operator[]: out of range in a row!" };
		if (!(column < m_columns)) throw OutOfRange{ "Matrix::operator[]: out of range in a column!" };

		return m_data[row * m_columns + column];
	}

	int& operator[](Size row, Size column) {
		return const_cast<int&>(std::as_const(*this)[row, column]);
	}
	

	Matrix& operator+=(const Matrix& m);
	Matrix& operator+=(int value);

	friend Matrix operator+(const Matrix& m1, const Matrix& m2);

	friend Matrix operator-(const Matrix& m1, const Matrix& m2);

};



#endif