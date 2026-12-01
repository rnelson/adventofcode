#ifndef ADVENT2026_DAY_H
#define ADVENT2026_DAY_H

#include <iostream>

class Day {
public:
    virtual ~Day() = default;

    virtual void run() {
        std::cerr << "error: run() undefined" << std::endl;
    }
};

#endif //ADVENT2026_DAY_H
