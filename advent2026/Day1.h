#ifndef ADVENT2026_DAY1_H
#define ADVENT2026_DAY1_H
#include "Day.h"
#include "helpers.h"

class Day1 : public Day {
public:
    void run() override;
};

inline void Day1::run() {
    std::cout << "This is day 1." << std::endl;

    const auto testInput = readFile("test/Day01.txt");
    const auto realInput = readFile("real/Day01.txt");

    for (auto i : testInput) {
        std::cout << i << std::endl;
    }
}

#endif //ADVENT2026_DAY1_H
