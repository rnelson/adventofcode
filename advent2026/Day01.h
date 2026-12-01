#ifndef ADVENT2026_DAY01_H
#define ADVENT2026_DAY01_H
#include "Day.h"

class Day01 : public Day {
public:
    Day01() : Day("Day01") {}
protected:
    std::string partA(const std::list<std::string> input) override {
        std::string result;

        for (const auto& line : input) {
            result += line;
        }

        return result;
    }

    std::string partB(const std::list<std::string> input) override {
        std::string result;

        for (const auto& line : input) {
            result += line;
        }

        return result;
    }
};

#endif //ADVENT2026_DAY01_H
