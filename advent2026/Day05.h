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
		std::string result;
		std::set<mw_value> uniqueValues;

		for (const auto &line: input) {
			const auto tokens = aoc2026::split_string(line);
			const auto permutations = aoc2026::get_permutations(tokens);

			for (const auto &permutation: permutations) {
				// Combine the individual tokens back into a big line
				std::string permutatedLine;
				for (const auto &token: permutation) {
					permutatedLine += token + " ";
				}

				Microwave mw;
				mw.press(permutatedLine);
				uniqueValues.emplace(mw.value());

				std::cout << permutatedLine << ": " << mw.value() << std::endl;
			}

			/*
			result += line;
			Microwave mw;
			mw.press(line);
			std::cout << "value: " << mw.value() << std::endl;
			*/
		}

		return std::to_string(std::accumulate(uniqueValues.begin(), uniqueValues.end(), 0));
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
