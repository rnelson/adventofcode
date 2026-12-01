#include <iostream>
#include "Day.h"
#include "DayPicker.h"
#include "helpers.h"

int main() {
    std::cout << R"(    ______  ____    __  __  ____    __  __  ______      _____   ____        ____     _____   ____    ____ )" << std::endl;
    std::cout << R"(   /  _  \/\  _`\ /\ \/\ \/\  _`\ /\ \/\ \/\__  _\    /\  __`\/\  _`\     /\  _`\  /\  __`\/\  _`\ /\  _`\ )" << std::endl;
    std::cout << R"(   \ \ \L\ \ \ \/\ \ \ \ \ \ \ \L\_\ \ `\\ \/_/\ \/    \ \ \/\ \ \ \L\_\   \ \ \/\_\\ \ \/\ \ \ \/\ \ \ \L\_\ )" << std::endl;
    std::cout << R"(    \ \  __ \ \ \ \ \ \ \ \ \ \  _\L\ \ , ` \ \ \ \     \ \ \ \ \ \  _\/    \ \ \/_/_\ \ \ \ \ \ \ \ \ \  _\L )" << std::endl;
    std::cout << R"(     \ \ \/\ \ \ \_\ \ \ \_/ \ \ \L\ \ \ \`\ \ \ \ \     \ \ \_\ \ \ \/      \ \ \L\ \\ \ \_\ \ \ \_\ \ \ \L\ \ )" << std::endl;
    std::cout << R"(      \ \_\ \_\ \____/\ `\___/\ \____/\ \_\ \_\ \ \_\     \ \_____\ \_\       \ \____/ \ \_____\ \____/\ \____/ )" << std::endl;
    std::cout << R"(       \/_/\/_/\/___/  `\/__/  \/___/  \/_/\/_/  \/_/      \/_____/\/_/        \/___/   \/_____/\/___/  \/___/ )" << std::endl;
    std::cout << R"(                                                ___       __      ___      ____ )" << std::endl;
    std::cout << R"(                                              /'___`\   /'__`\  /'___`\   /'___\ )" << std::endl;
    std::cout << R"(                                             /\_\ /\ \ /\ \/\ \/\_\ /\ \ /\ \__/ )" << std::endl;
    std::cout << R"(                                             \/_/// /__\ \ \ \ \/_/// /__\ \  _``\ )" << std::endl;
    std::cout << R"(                                             // /_\ \\ \ \_\ \ // /_\ \\ \ \L\ \ )" << std::endl;
    std::cout << R"(                                             /\______/ \ \____//\______/ \ \____/ )" << std::endl;
    std::cout << R"(                                               \/_____/   \/___/ \/_____/   \/___/ )" << std::endl;
    std::cout << std::endl << std::endl << std::endl;

    int dayNumber = -1;
    std::cout << "Day? ";
    std::cin >> dayNumber;
    std::cout << std::endl << std::endl;

    try {
        Day *day = DayPicker::get_day(dayNumber);
        day->run();

        return 0;
    } catch (std::exception& e) {
        std::cerr << e.what() << std::endl;
        std::cerr << "unknown day " << dayNumber << ", terminating" << std::endl;
        get_enter();

        return -1;
    }
}
