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
		aoc2026::structures::Grid<char> grid(input.size(), input.front().length());
		buildGrid(grid, input);

		const auto squares = findSquares(grid);
		return std::to_string(squares.size());
	}

	std::string partB(const std::list<std::string> &input) override {
		aoc2026::structures::Grid<char> grid(input.size(), input.front().length());
		buildGrid(grid, input);

		const auto squares = findSquares(grid, true);
		return std::to_string(squares.size());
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

	static std::set<std::pair<std::pair<std::size_t, std::size_t>, std::tuple<std::pair<std::size_t, std::size_t>, std::pair<std::size_t, std::size_t>, std::pair<std::size_t, std::size_t>>>> findSquares(aoc2026::structures::Grid<char> &grid, bool allowRotation = false) {
		std::set<std::pair<std::pair<std::size_t, std::size_t>, std::tuple<std::pair<std::size_t, std::size_t>, std::pair<std::size_t, std::size_t>, std::pair<std::size_t, std::size_t>>>> result;

		const auto forest = grid.find_all('#');

		for (const auto tree : forest) {
			for (const auto otherTree : forest) {
				// Don't look at this same tree, and only look at other trees in the same row
				if (tree.first == otherTree.first && tree.second == otherTree.second) continue;

				if (tree.first > otherTree.first || otherTree.second <= tree.second) continue;

				// Find our deltas
				const auto deltaRow = static_cast<long long>(otherTree.first) - static_cast<long long>(tree.first);
				const auto deltaCol = static_cast<long long>(tree.second) - static_cast<long long>(otherTree.second);

				// If we aren't allowing rotation, don't do a `deltaRow` that isn't 0
				if (!allowRotation && deltaRow != 0) continue;

				// Always take `tree` to be the upper left point in the square, then just make our next three
				auto expectedOne = otherTree;
				auto expectedTwo = std::make_pair(otherTree.first + deltaCol, otherTree.second + deltaRow);
				auto expectedThree = std::make_pair(tree.first + deltaCol, tree.second + deltaRow);

				// Move on if any of our expected points are out of the boundaries of the grid
				if (expectedOne.first < 0 || expectedOne.first > grid.rows() ||
					expectedOne.second < 0 || expectedOne.second > grid.cols() ||
					expectedTwo.first < 0 || expectedTwo.first > grid.rows() ||
					expectedTwo.second < 0 || expectedTwo.second > grid.cols())
					continue;

				// And finally, check to see if those three points all have trees
				if (forest.contains(expectedOne) && forest.contains(expectedTwo)) {
					result.emplace(tree, std::make_tuple(otherTree, expectedOne, expectedTwo));
				}
			}
		}

		return result;
	}
};

#endif // ADVENT2026_DAY03_H
