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
        loadInput(dayName + ".txt");
        const auto testA = partA(testInput);
        const auto testB = partB(testInput);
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
    std::list<std::string> testInput;
    std::list<std::string> realInput;

    void loadInput(const std::string &filename) {
        testInput = read_file("test/" + filename);
        realInput = read_file("real/" + filename);
    }

    virtual std::string partA(const std::list<std::string> &input) { return ""; }
    virtual std::string partB(const std::list<std::string> &input) { return ""; }
};

#endif //ADVENT2026_DAY_H
