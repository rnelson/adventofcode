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
