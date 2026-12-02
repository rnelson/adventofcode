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
		std::cout << "sorted program: " << program << std::endl;
		return partA(std::list {program});
	}

private:
	const std::string segment_ = "roygbv";

	[[nodiscard]] static std::string sort_program(const std::string &program) {
		std::string sortedProgram;

		// Count the number of instances of each waypoint letter
		const auto rCount = std::ranges::count(program, 'r');
		const auto oCount = std::ranges::count(program, 'o');
		const auto yCount = std::ranges::count(program, 'y');
		const auto gCount = std::ranges::count(program, 'g');
		const auto bCount = std::ranges::count(program, 'b');
		const auto vCount = std::ranges::count(program, 'v');

		// ...and simply add them in order from furthest to closest, knowing we will always
		// start at a waypoint 'r'
		for (auto i = 0; i < rCount; i++) { sortedProgram.append("r"); }
		for (auto i = 0; i < vCount; i++) { sortedProgram.append("v"); }
		for (auto i = 0; i < bCount; i++) { sortedProgram.append("b"); }
		for (auto i = 0; i < gCount; i++) { sortedProgram.append("g"); }
		for (auto i = 0; i < yCount; i++) { sortedProgram.append("y"); }
		for (auto i = 0; i < oCount; i++) { sortedProgram.append("o"); }

		return sortedProgram;
	}

	[[nodiscard]] std::string::size_type goto_next_segment(const char currentWaypoint, const char destinationWaypoint) const {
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

#endif //ADVENT2026_DAY02_H
