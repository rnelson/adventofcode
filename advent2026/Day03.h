#ifndef ADVENT2026_DAY03_H
#define ADVENT2026_DAY03_H
#include "Day.h"

class Day03 : public Day {
public:
	Day03() : Day("Day03") {}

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

#endif // ADVENT2026_DAY03_H
