#ifndef ADVENT2026_DAYPICKER_H
#define ADVENT2026_DAYPICKER_H

#include <iostream>

#include "Day.h"
#include "Day01.h"
#include "Day02.h"
#include "Day03.h"
#include "Day04.h"

class DayPicker {
public:
	static Day *get_day(const int dayNumber) {
		Day *day;

		switch (dayNumber) {
			case 1:
				day = new Day01();
				break;
			case 2:
				day = new Day02();
				break;
			case 3:
				day = new Day03();
				break;
			case 4:
				day = new Day04();
				break;
			default:
				throw std::range_error("unknown day");
		}

		return day;
	}
};

#endif // ADVENT2026_DAYPICKER_H
