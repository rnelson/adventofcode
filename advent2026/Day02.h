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
		const auto& program = std::string("rybryb");
		const auto uniq = aoc2026::get_unique_characters(program);
		std::string::size_type distance = 0;

		auto currentWaypoint = program.at(0);

		auto available_letters = uniq;
		while (!available_letters.empty()) {
			auto bestOption = find_furthest_segment(currentWaypoint, available_letters);
			distance += std::ranges::count(program, bestOption.first) * bestOption.second;

			available_letters = available_letters.erase(program.find(currentWaypoint));
			currentWaypoint = bestOption.first;
		}

		return std::to_string(distance);
	}

	std::string partB2(const std::list<std::string> &input) {
		const auto& program = std::string("rybryb");
		auto currentWaypoint = segment_.at(0);
		const auto uniq = aoc2026::get_unique_characters(program);
		std::string::size_type distance = 0;

		auto available_letters = uniq;
		while (!available_letters.empty()) {
			std::cout << "[[available_letters=" << available_letters << "]]" << std::endl;
			auto waypoint = available_letters.front();
			auto distancePer = goto_next_segment(currentWaypoint, waypoint);
			auto waypointLocation = 0;

			for (auto i = 1; i < available_letters.size(); i++) {
				auto alternateWaypoint = available_letters.at(i);
				auto alternateDistancePer = goto_next_segment(currentWaypoint, alternateWaypoint);

				if (alternateDistancePer > distancePer) {
					waypoint = alternateWaypoint;
					distancePer = alternateDistancePer;
					waypointLocation = i;

					std::cout << "[[alternateDistancePer(" << alternateDistancePer << ") > distancePer(" << distancePer << ")]]" << std::endl;
					std::cout << "[[[waypoint=" << waypoint << ", distancePer=" << distancePer << ", waypointLocation=" << waypointLocation << "]]]" << std::endl;
				}
			}

			// Our next longest move is always the same waypoint type, so do all of that waypoint
			distance += std::ranges::count(program, waypoint) * distancePer;

			// Remove this waypoint from the available options
			std::cout << "(( available_letters: " << available_letters << " -> ";
			available_letters = available_letters.erase(waypointLocation);
			std::cout << available_letters << "))" << std::endl;
		}

		return std::to_string(distance);
	}

private:
	const std::string segment_ = "roygbv";

	[[nodiscard]] std::pair<char, std::string::size_type> find_furthest_segment(const char currentWaypoint, const std::string &availableWaypoints) const {
		char bestWaypoint = '?';
		std::string::size_type bestWaypointDistance = -1;

		for (const auto &ch: availableWaypoints) {
			const auto distance = goto_next_segment(currentWaypoint, ch);
			std::cout << ">> (considering " << ch << " at a distance of " << distance << ")" << std::endl;
			if (distance > bestWaypointDistance) {
				bestWaypoint = ch;
				bestWaypointDistance = distance;
			}
		}

		std::cout << ">> best option from " << currentWaypoint << " is " << bestWaypoint << " at a distance of " << bestWaypointDistance << std::endl;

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
