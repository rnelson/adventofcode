#ifndef ADVENT2026_DAY02_H
#define ADVENT2026_DAY02_H
#include "Day.h"

class Day02 : public Day {
public:
	Day02() : Day("Day02") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		const auto &program = input.front();
		auto currentWaypoint = segment_.at(0);
		std::string::size_type waypointIndex = 0;

		for (auto programIndex = 0; programIndex < program.length(); programIndex++) {
			waypointIndex += goto_next_segment(currentWaypoint, program.at(programIndex));
			currentWaypoint = program.at(programIndex);
		}

		return std::to_string(waypointIndex);
	}

	std::string partB(const std::list<std::string> &input) override {
		const auto &program = sort_program(input.front());
		return partA(std::list{program});
	}

private:
	const std::string segment_ = "roygbv";

	static bool sorted_compare(const char &a, const char &b) {
		static std::map<char, int> valueMap = {{'r', 0}, {'v', 1}, {'b', 2}, {'g', 3}, {'o', 4}, {'y', 5}};

		return valueMap[a] < valueMap[b];
	}

	[[nodiscard]] static std::string sort_program(const std::string &program) {
		std::string sortedProgram = program;
		std::ranges::sort(sortedProgram, sorted_compare);

		return sortedProgram;
	}

	[[nodiscard]] std::string::size_type goto_next_segment(const char currentWaypoint,
														   const char destinationWaypoint) const {
		const auto ch = segment_.find(currentWaypoint);

		// Get the index of the destination in our string
		const auto location = segment_.find(destinationWaypoint);

		// If for some reason we were given an invalid value, throw an exception. This should not happen
		if (location == std::string::npos) {
			throw std::out_of_range("waypoint " + std::to_string(destinationWaypoint) + " not found");
		}

		// Same letter? Full distance
		if (currentWaypoint == destinationWaypoint) {
			return segment_.length();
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
};

#endif // ADVENT2026_DAY02_H
