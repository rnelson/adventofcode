#ifndef ADVENT2026_DAY_H
#define ADVENT2026_DAY_H

#include <iostream>
#include <list>
#include <utility>

#include "helpers.h"

class Day {
public:
	explicit Day(std::string name) : dayName(std::move(name)) {}

	virtual ~Day() = default;

	void run() {
		loadInput(dayName);
		const auto testA = partA(testInputA);
		const auto testB = partB(testInputB);
		const auto realA = partA(realInput);
		const auto realB = partB(realInput);

		std::cout << dayName << std::endl << "-----" << std::endl;
		std::cout << "Test A:     " << testA << std::endl;
		std::cout << "Test B:     " << testB << std::endl;
		std::cout << "Real A:     " << realA << std::endl;
		std::cout << "Real B:     " << realB << std::endl;
	}

protected:
	std::string dayName;
	std::list<std::string> testInputA;
	std::list<std::string> testInputB;
	std::list<std::string> realInput;

	void loadInput(const std::string &filename) {
		// The real input is always shared between both parts
		realInput = aoc2026::read_file("real/" + filename + ".txt");

		// Best test may be split into two
		try {
			testInputA = aoc2026::read_file("test/" + filename + ".txt");
			testInputB = testInputA;
		} catch (const std::exception &e) {
			testInputA = aoc2026::read_file("test/" + filename + "a.txt");
			testInputB = aoc2026::read_file("test/" + filename + "b.txt");
		}
	}

	virtual std::string partA(const std::list<std::string> &input) { return ""; }
	virtual std::string partB(const std::list<std::string> &input) { return ""; }
};

#endif // ADVENT2026_DAY_H
