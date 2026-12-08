#ifndef ADVENT2026_DAY08_H
#define ADVENT2026_DAY08_H
#include "Day.h"

class Day08 : public Day {
public:
	Day08() : Day("Day08") {}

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

#endif // ADVENT2026_DAY08_H
