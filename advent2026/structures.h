#ifndef ADVENT2026_STRUCTURES_H
#define ADVENT2026_STRUCTURES_H
#include <mdspan>
#include <string>

namespace aoc2026::structures {
	template<typename T>
	class Grid {
	public:
		Grid(const std::size_t rows, const std::size_t cols) {
			this->cols_ = cols;
			this->rows_ = rows;

			for (std::size_t column = 0; column < cols; column++) {
				for (std::size_t row = 0; row < rows; row++) {
					this->data_.push_back({});
				}
			}

			this->dataSpan_ = std::mdspan(this->data_.data(), this->rows_, this->cols_);
		}

		[[nodiscard]] int rows() const { return static_cast<int>(this->rows_); }

		[[nodiscard]] int cols() const { return static_cast<int>(this->cols_); }

		[[nodiscard]] int size() const { return rows() * cols(); }

		void set(const std::size_t column, const std::size_t row, const T value) {
			auto ms = std::mdspan(this->data_.data(), this->rows_, this->cols_);
			this->dataSpan_[row, column] = value;
		}

		T get(const std::size_t column, const std::size_t row) { return this->dataSpan_[row, column]; }

		std::string to_string() {
			std::string result;

			for (std::size_t column = 0; column < this->cols_; column++) {
				for (std::size_t row = 0; row < this->rows_; row++) {
					auto item = this->dataSpan_[row, column];
					result.append(std::format("{}", item));
					result.append(" ");
				}

				result.append("\n");
			}

			return result;
		}

		std::set<std::pair<std::size_t, std::size_t>> find_all(T value) {
			std::set<std::pair<std::size_t, std::size_t>> result;

			for (std::size_t row = 0; row < this->rows_; row++) {
				for (std::size_t column = 0; column < this->cols_; column++) {
					if (value == this->dataSpan_[row, column]) {
						result.emplace(row, column);
					}
				}
			}

			return result;
		}

	private:
		std::vector<T> data_;
		std::size_t cols_;
		std::size_t rows_;
		std::mdspan<T, std::dextents<std::size_t, 2>> dataSpan_;
	};
} // namespace aoc2026::structures

#endif // ADVENT2026_STRUCTURES_H
