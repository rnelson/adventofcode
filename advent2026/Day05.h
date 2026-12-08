#ifndef ADVENT2026_DAY04_H
#define ADVENT2026_DAY04_H
#include <numeric>
#include "Day.h"
#include "microwave/Microwave.h"


class Day05 : public Day {
public:
	Day05() : Day("Day05") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		std::set<mw_value> uniqueValues;

		// std::vector(input.begin(), input.end())
		auto *inputArray = new std::string[input.size()];
		std::ranges::copy(input, inputArray);
		const auto perms = aoc2026::get_permutations(inputArray, 3);

		for (const auto &line: input) {
			const auto tokens = aoc2026::split_string(line);
			const auto permutations = aoc2026::get_permutations(tokens);

			for (const auto &permutation: permutations) {
				const auto permutatedLine = aoc2026::combine(permutation);

				Microwave mw;
				mw.press(permutatedLine);
				uniqueValues.emplace(mw.value());

				std::cout << permutatedLine << ": " << mw.value() << std::endl;
			}
		}

		mw_value result{0};
		for (const auto &value: uniqueValues) {
			result += value;
		}

		return std::to_string(result);
	}

	std::string partB(const std::list<std::string> &input) override {
		std::string result;

		for (const auto &line: input) {
			result += line;
		}

		return result;
	}
};

#endif // ADVENT2026_DAY04_H
