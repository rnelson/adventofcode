#ifndef ADVENT2026_DAYPICKER_H
#define ADVENT2026_DAYPICKER_H

#include "Day.h"
#include "Day01.h"
#include "Day02.h"
#include "Day03.h"
#include "Day05.h"
#include "Day07.h"
#include "Day08.h"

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
			case 5:
				day = new Day05();
				break;
			case 7:
				day = new Day07();
				break;
			case 8:
				day = new Day08();
				break;
			default:
				throw std::range_error("unknown day");
		}

		return day;
	}
};

#endif // ADVENT2026_DAYPICKER_H
