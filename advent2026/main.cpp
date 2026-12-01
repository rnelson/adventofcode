#include <iostream>
#include "Day.h"
#include "DayPicker.h"
#include "helpers.h"

int main() {
    std::cout << "              ADVENT OF CODE" << std::endl;
    std::cout << "                    2026" << std::endl;
    std::cout << std::endl << std::endl;

    int dayNumber = -1;
    std::cout << "Day? ";
    std::cin >> dayNumber;
    std::cout << std::endl << std::endl;

    try {
        Day *day = DayPicker::get_day(dayNumber);
        day->run();

        return 0;
    } catch (std::exception& e) {
        std::cerr << "unknown day " << dayNumber << ", terminating" << std::endl;
        get_enter();

        return -1;
    }
}
