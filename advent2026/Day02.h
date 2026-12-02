#ifndef ADVENT2026_DAY02_H
#define ADVENT2026_DAY02_H
#include "Day.h"

class Day02 : public Day {
public:
	Day02() : Day("Day02") {}

private:
	const std::string segment_ = "roygbv";

	[[nodiscard]] std::string::size_type goto_next_segment(const char currentWaypoint, const char destinationWaypoint) const {
		auto ch = segment_.find(currentWaypoint);

		// Get the index of the destination in our string
		const auto location = segment_.find(destinationWaypoint);

		// If for some reason we were given an invalid value, throw an exception. This should not happen
		if (location == std::string::npos) {
			throw std::out_of_range("waypoint " + std::to_string(destinationWaypoint) + " not found");
		}

		// If we advanced forward without having to loop, just return the distance we moved
		if (ch < location) {
			return location - ch;
		}

		// If not, time to do some math. Start with the remainder of the size of `segment_`
		std::string::size_type result = segment_.length() - ch;
		result += location;

		return result;
	}

protected:
	std::string partA(const std::list<std::string> &input) override {
		const auto& program = input.front();
		auto currentWaypoint = segment_.at(0);
		std::string::size_type waypointIndex = 0;

		for (auto programIndex = 0; programIndex < program.length(); programIndex++) {
			waypointIndex += goto_next_segment(currentWaypoint, program.at(programIndex));
			currentWaypoint = program.at(programIndex);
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
