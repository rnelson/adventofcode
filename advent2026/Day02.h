#ifndef ADVENT2026_DAY02_H
#define ADVENT2026_DAY02_H
#include "Day.h"

class Day02 : public Day {
public:
	Day02() : Day("Day02") {}

private:
	const std::string program_ = "obbvb";

protected:
	std::string partA(const std::list<std::string> &input) override {
		const auto& waypoints = input.front();

		std::string::size_type waypointIndex = 0;

		for (auto programIndex = 0; programIndex < program_.length(); programIndex++) {
			if (const auto location = waypoints.find(program_.at(programIndex), waypointIndex + 1); location != std::string::npos) {
				std::cout << "found " << program_.at(programIndex) << " at " << location << std::endl;
				waypointIndex = location;
			}
		}

		return std::to_string(waypointIndex);
	}

	std::string partB(const std::list<std::string> &input) override {
		std::string result;

		for (const auto &line: input) {
			result += line;
		}

		return result;
	}
};

#endif //ADVENT2026_DAY02_H
