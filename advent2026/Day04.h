#ifndef ADVENT2026_DAY04_H
#define ADVENT2026_DAY04_H
#include "Day.h"

class Day04 : public Day {
public:
	Day04() : Day("Day04") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		std::string result;

		for (const auto &line: input) {
			result += line;
		}

		return result;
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
