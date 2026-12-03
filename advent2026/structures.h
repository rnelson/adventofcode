#ifndef ADVENT2026_STRUCTURES_H
#define ADVENT2026_STRUCTURES_H
#include <string>

namespace aoc2026::structures {
	template <typename T>
	class Grid {
	public:
		Grid(const std::size_t cols, const std::size_t rows) {
			this->cols = cols;
			this->rows = rows;

			this->data = new T[cols * rows + 1];
			for (std::size_t column = 0; column < cols; column++) {
				for (std::size_t row = 0; row < rows; row++) {
					this->data[position(column, row)] = ' ';
				}
			}
			this->data[position(cols, rows) + 1] = '\0';
		}

		~Grid() {
			delete[] this->data;
		}

		void set(const std::size_t column, const std::size_t row, const T value) {
			this->data[position(column, row)] = value;
		}

		T get(const std::size_t column, const std::size_t row) {
			return this->data[position(column, row)];
		}

		std::string to_string() {
			std::string result;

			for (std::size_t column = 0; column < this->cols; column++) {
				for (std::size_t row = 0; row < this->rows; row++) {
					result += std::to_string(get(column, row));
					result += std::string(" ");
				}
			}

			return result;
		}

	private:
		T *data;
		std::size_t cols;
		std::size_t rows;

		[[nodiscard]] std::size_t position(const std::size_t column, const std::size_t row) const {
			return row * this->rows + column;
		}
	};
}

#endif // ADVENT2026_STRUCTURES_H
