#ifndef ADVENT2026_DAYPICKER_H
#define ADVENT2026_DAYPICKER_H

#include <iostream>

#include "Day.h"
#include "Day1.h"

class DayPicker {
public:
    static Day *get_day(const int dayNumber) {
        Day *day;

        switch (dayNumber) {
            case 1:
                day = new Day1();
                break;
            default:
                throw std::range_error("unknown day");
        }

        return day;
    }
};

#endif //ADVENT2026_DAYPICKER_H
