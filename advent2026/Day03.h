#ifndef ADVENT2026_DAY03_H
#define ADVENT2026_DAY03_H
#include "Day.h"
#include "structures.h"

class Day03 : public Day {
public:
	Day03() : Day("Day03") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		aoc2026::structures::Grid<char> grid(input.front().length(), input.front().length());
		// buildTestGrid(grid);
		buildGrid(grid, input);

		return grid.to_string();
	}

	std::string partB(const std::list<std::string> &input) override {
		std::string result;

		for (const auto &line: input) {
			result += line;
		}

		return result;
	}

private:
	static void buildTestGrid(aoc2026::structures::Grid<char> &grid) {
		// clang-format off
		// @formatter:off

		grid.set(0, 0, '#'); grid.set(1, 0, '.'); grid.set(2, 0, '#'); grid.set(3, 0, '#'); grid.set(4, 0, '#');
		grid.set(0, 1, '.'); grid.set(1, 1, '#'); grid.set(2, 1, '#'); grid.set(3, 1, '.'); grid.set(4, 1, '#');
		grid.set(0, 2, '#'); grid.set(1, 2, '#'); grid.set(2, 2, '.'); grid.set(3, 2, '#'); grid.set(4, 2, '#');
		grid.set(0, 3, '.'); grid.set(1, 3, '#'); grid.set(2, 3, '.'); grid.set(3, 3, '#'); grid.set(4, 3, '.');
		grid.set(0, 4, '.'); grid.set(1, 4, '#'); grid.set(2, 4, '#'); grid.set(3, 4, '.'); grid.set(4, 4, '#');
		grid.set(0, 5, 'F'); grid.set(1, 5, 'A'); grid.set(2, 5, 'R'); grid.set(3, 5, 'T'); grid.set(4, 5, 'S');

		// @formatter:on
		// clang-format on
	}

	static void buildGrid(aoc2026::structures::Grid<char> &grid, const std::list<std::string> &input) {
		std::size_t row = 0;

		for (const auto &line: input) {
			for (std::size_t i = 0; i < line.length(); i++) {
				grid.set(i, row, line.at(i));
			}

			row++;
		}
	}
};

#endif // ADVENT2026_DAY03_H
