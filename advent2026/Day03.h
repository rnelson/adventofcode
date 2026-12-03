#ifndef ADVENT2026_DAY03_H
#define ADVENT2026_DAY03_H
#include <cstdlib>
#include "Day.h"
#include "structures.h"

class Day03 : public Day {
public:
	Day03() : Day("Day03") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		aoc2026::structures::Grid<char> grid(input.front().length(), input.front().length());
		buildGrid(grid, input);

		// return grid.to_string();

		auto squares = findSquares(grid);
		return std::to_string(squares.size());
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

	static std::vector<std::pair<std::pair<std::size_t, std::size_t>, std::size_t>> findSquares(aoc2026::structures::Grid<char> &grid) {
		std::vector<std::pair<std::pair<std::size_t, std::size_t>, std::size_t>> result;

		const auto forest = grid.find_all('#');

		for (const auto tree : forest) {
			for (const auto otherTree : forest) {
				// Don't look at this same tree, and only look at other trees in the same row
				if (tree.first == otherTree.first && tree.second == otherTree.second) continue;
				if (tree.first != otherTree.first) continue;

				// Figure out how far away the other tree is
				const auto distance = abs(static_cast<long long>(tree.second) - static_cast<long long>(otherTree.second));

				auto expectedOne = std::make_pair(tree.first + distance, tree.second);
				auto expectedTwo = std::make_pair(tree.first + distance, tree.second + distance);

				if (forest.contains(expectedOne) && forest.contains(expectedTwo)) {
					result.emplace_back(tree, distance);
				}
			}
		}

		// auto rows = grid.rows();
		// auto cols = grid.cols();
		//
		// for (std::size_t row = 0; row < rows; row++) {
		// 	for (std::size_t col = 0; col < cols; col++) {
		// 		//
		// 	}
		// }

		return result;
	}
};

#endif // ADVENT2026_DAY03_H
