#ifndef ADVENT2026_DAY02_H
#define ADVENT2026_DAY02_H
#include "Day.h"

class Day02 : public Day {
public:
    Day02() : Day("Day02") {}
protected:
    std::string partA(const std::list<std::string> &input) override {
        std::string result;

        for (const auto& line : input) {
            result += line;
        }

        return result;
    }

    std::string partB(const std::list<std::string> &input) override {
        std::string result;

        for (const auto& line : input) {
            result += line;
        }

        return result;
    }
};

#endif //ADVENT2026_DAY02_H
