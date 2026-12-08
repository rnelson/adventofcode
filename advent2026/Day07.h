#ifndef ADVENT2026_DAY07_H
#define ADVENT2026_DAY07_H
#include <omp.h>
#include "Day.h"

using d7c_t = long long;
using D7Map = std::map<std::string, std::pair<d7c_t, d7c_t>>;

class Day07Coordinate {
public:
	Day07Coordinate(const d7c_t f, const d7c_t s) : first(f), second(s) {
		omp_set_dynamic(0);
		omp_set_num_threads(16);
	}

	d7c_t first;
	d7c_t second;
};

class Day07 : public Day {
public:
	Day07() : Day("Day07") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		const auto map = parse(input);
		auto coordinates =
				std::string(std::to_string(map.at("SHOVEL").first) + "," + std::to_string(map.at("SHOVEL").second));
		return coordinates;
	}

	std::string partB(const std::list<std::string> &input) override {
		const auto &special = std::string("X");
		const auto map = parse(input, special);
		auto coordinates =
				std::string(std::to_string(map.at(special).first) + "," + std::to_string(map.at(special).second));
		return coordinates;
	}

	[[nodiscard]] static D7Map parse(const std::list<std::string> &input, const std::string &special = std::string("SHOVEL")) {
		D7Map result;
		std::vector<std::string> unknownList = aoc2026::list_to_vector<std::string>(input);
		bool loopAgain = true;
		int i, cnt = 0;

		// If OpenMP doesn't work, could find instructions that don't matter, working backwards from `special` and only
		// process those. It'd be a big bit of preprocessing of `unknownList`

		#pragma omp parallel default(none) private(i) shared(result, unknownList, loopAgain, input, special, cnt)
		while (loopAgain) {
			loopAgain = false;

			std::vector<std::string> instructions = unknownList;
			unknownList.clear();

			#pragma omp for
			for (i = 0; i < instructions.size(); i++) {
				const auto &line = instructions.at(i);
				std::string name;
				std::pair<d7c_t, d7c_t> location;

				if (!can_locate(line, result, name, location)) {
					loopAgain = true;
					unknownList.push_back(line);
				} else {
					if (special == name) {
						loopAgain = false;
						break;
					}
				}

				std::cout << ">> loop " << ++cnt << std::endl;
			}
		}


		return result;
	}

	[[nodiscard]] static bool can_locate(const std::string &input, D7Map &map, std::string &name,
										 std::pair<d7c_t, d7c_t> &location) {
		const auto bits = aoc2026::split_string(input);

		if (input.contains(" is at ")) {
			const auto &constantLocation = bits[3];
			const auto indexPosition = constantLocation.find_first_of(',');

			if (std::string::npos == indexPosition) {
				throw std::format_error("cannot find , in position " + constantLocation);
			}

			name = bits[0];
			location = std::pair(aoc2026::strtol(constantLocation.substr(0, indexPosition)),
								 aoc2026::strtol(constantLocation.substr(indexPosition + 1)));
			map.emplace(name, location);
			return true;
		}

		if (input.contains(" from ")) {
			const auto &relativeName = bits[4];
			const auto &relativeLocation = bits[2];
			const auto indexPosition = relativeLocation.find_first_of(',');

			if (std::string::npos == indexPosition) {
				throw std::format_error("cannot find , in position " + relativeLocation);
			}

			if (!map.contains(relativeName)) {
				return false;
			}

			const auto f = map.at(relativeName).first + aoc2026::strtol(relativeLocation.substr(0, indexPosition));
			const auto s = map.at(relativeName).second + aoc2026::strtol(relativeLocation.substr(indexPosition + 1));

			name = bits[0];
			location = std::pair(f, s);
			map.emplace(name, location);
			return true;
		}

		if (input.contains(" is between ")) {
			const auto &relativeOneName = bits[3];
			const auto &relativeTwoName = bits[5];

			if (!map.contains(relativeOneName) || !map.contains(relativeTwoName)) {
				return false;
			}

			const auto [relativeOneFirst, relativeOneSecond] = map[relativeOneName];
			const auto [relativeTwoFirst, relativeTwoSecond] = map[relativeTwoName];

			name = bits[0];
			location =
					std::pair((relativeOneFirst + relativeTwoFirst) / 2, (relativeOneSecond + relativeTwoSecond) / 2);
			map.emplace(name, location);
			return true;
		}

		return false;
	}
};

#endif // ADVENT2026_DAY07_H
