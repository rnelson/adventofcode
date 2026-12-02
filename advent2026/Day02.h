#ifndef ADVENT2026_DAY02_H
#define ADVENT2026_DAY02_H
#include "Day.h"

class Day02 : public Day {
public:
	Day02() : Day("Day02") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		const auto& program = std::string("obbvb");
		auto currentWaypoint = segment_.at(0);
		std::string::size_type waypointIndex = 0;

		for (auto programIndex = 0; programIndex < program.length(); programIndex++) {
			waypointIndex += goto_next_segment(currentWaypoint, program.at(programIndex));
			currentWaypoint = program.at(programIndex);
		}

		return std::to_string(waypointIndex);
	}

	std::string partB(const std::list<std::string> &input) override {
		const auto& program = input.front(); // std::string("rybryb");
		const auto uniq = aoc2026::get_unique_characters(program);
		std::string::size_type distance = 0;

		auto currentWaypoint = program.at(0);

		auto available_letters = uniq;
		while (!available_letters.empty()) {
			// Find the best option, that which is the furthest from our starting point
			auto [bestWaypoint, bestWaypointDistance] = find_furthest_segment(currentWaypoint, available_letters);

			// Add that distance times the number of occurrences in the program
			distance += std::ranges::count(program, bestWaypoint) * bestWaypointDistance;

			// Remove that waypoint from the available options
			available_letters.erase(std::ranges::remove(available_letters, bestWaypoint).begin(), available_letters.end());

			// Update our waypoint to the next best
			auto [nextBestWaypoint, nextBestWaypointDistance] = find_furthest_segment(currentWaypoint, available_letters);
			currentWaypoint = nextBestWaypoint;
		}

		return std::to_string(distance);
	}

private:
	const std::string segment_ = "roygbv";

	[[nodiscard]] std::pair<char, std::string::size_type> find_furthest_segment(const char currentWaypoint, const std::string &availableWaypoints) const {
		char bestWaypoint = '?';
		std::string::size_type bestWaypointDistance = 0;

		//std::cout << ">>>>> availableWaypoints: " << availableWaypoints << std::endl;

		for (const auto &ch: availableWaypoints) {
			const auto distance = goto_next_segment(currentWaypoint, ch);
			//std::cout << ">> (considering " << ch << " at a distance of " << distance << ")" << std::endl;
			if (distance > bestWaypointDistance) {
				bestWaypoint = ch;
				bestWaypointDistance = distance;
			}
		}

		//std::cout << ">> best option from " << currentWaypoint << " is " << bestWaypoint << " at a distance of " << bestWaypointDistance << std::endl;

		return {bestWaypoint, bestWaypointDistance};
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
