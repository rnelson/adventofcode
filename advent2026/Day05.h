#ifndef ADVENT2026_DAY04_H
#define ADVENT2026_DAY04_H
#include "Day.h"
#include "microwave/Microwave.h"


class Day05 : public Day {
public:
	Day05() : Day("Day05") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		Microwave mw;

		std::string result;

		for (const auto &line: input) {
			result += line;
			mw.press(line);
			std::cout << "value: " << mw.value() << std::endl;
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
