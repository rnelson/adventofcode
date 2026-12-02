#include <iostream>
#include "Day.h"
#include "DayPicker.h"
#include "helpers.h"

int main(const int argc, char **argv) {
	// @formatter:off
	std::cout << R"(                AAA                                      CCCCCCCCCCCCC      222222222222222         000000000      222222222222222            66666666 )" << std::endl;
	std::cout << R"(               A:::A                                  CCC::::::::::::C     2:::::::::::::::22     00:::::::::00   2:::::::::::::::22         6::::::6 )" << std::endl;
	std::cout << R"(              A:::::A                               CC:::::::::::::::C     2::::::222222:::::2  00:::::::::::::00 2::::::222222:::::2       6::::::6 )" << std::endl;
	std::cout << R"(             A:::::::A                             C:::::CCCCCCCC::::C     2222222     2:::::2 0:::::::000:::::::02222222     2:::::2      6::::::6 )" << std::endl;
	std::cout << R"(            A:::::::::A            ooooooooooo    C:::::C       CCCCCC                 2:::::2 0::::::0   0::::::0            2:::::2     6::::::6 )" << std::endl;
	std::cout << R"(           A:::::A:::::A         oo:::::::::::oo C:::::C                               2:::::2 0:::::0     0:::::0            2:::::2    6::::::6 )" << std::endl;
	std::cout << R"(          A:::::A A:::::A       o:::::::::::::::oC:::::C                            2222::::2  0:::::0     0:::::0         2222::::2    6::::::6 )" << std::endl;
	std::cout << R"(         A:::::A   A:::::A      o:::::ooooo:::::oC:::::C                       22222::::::22   0:::::0 000 0:::::0    22222::::::22    6::::::::66666 )" << std::endl;
	std::cout << R"(        A:::::A     A:::::A     o::::o     o::::oC:::::C                     22::::::::222     0:::::0 000 0:::::0  22::::::::222     6::::::::::::::66 )" << std::endl;
	std::cout << R"(       A:::::AAAAAAAAA:::::A    o::::o     o::::oC:::::C                    2:::::22222        0:::::0     0:::::0 2:::::22222        6::::::66666:::::6 )" << std::endl;
	std::cout << R"(      A:::::::::::::::::::::A   o::::o     o::::oC:::::C                   2:::::2             0:::::0     0:::::02:::::2             6:::::6     6:::::6 )" << std::endl;
	std::cout << R"(     A:::::AAAAAAAAAAAAA:::::A  o::::o     o::::o C:::::C       CCCCCC     2:::::2             0::::::0   0::::::02:::::2             6:::::6     6:::::6 )" << std::endl;
	std::cout << R"(    A:::::A             A:::::A o:::::ooooo:::::o  C:::::CCCCCCCC::::C     2:::::2       2222220:::::::000:::::::02:::::2       2222226::::::66666::::::6 )" << std::endl;
	std::cout << R"(   A:::::A               A:::::Ao:::::::::::::::o   CC:::::::::::::::C     2::::::2222222:::::2 00:::::::::::::00 2::::::2222222:::::2 66:::::::::::::66 )" << std::endl;
	std::cout << R"(  A:::::A                 A:::::Aoo:::::::::::oo      CCC::::::::::::C     2::::::::::::::::::2   00:::::::::00   2::::::::::::::::::2   66:::::::::66 )" << std::endl;
	std::cout << R"(  AAAAAA                   AAAAAAA ooooooooooo           CCCCCCCCCCCCC     22222222222222222222     000000000     22222222222222222222     666666666 )" << std::endl;
	std::cout << std::endl << std::endl;
	// @formatter:on

	int dayNumber = -1;
	int returnValue = -1;

	if (argc == 1) {
		std::cout << "Day? ";
		std::cin >> dayNumber;
		std::cout << std::endl << std::endl;
	} else {
		char *p;
		const long i = strtol(argv[1], &p, 10);
		dayNumber = static_cast<int>(i);
	}

	auto ranAll = false;
	std::set<int> ranDays;

	aoc2026::timing::start_timer();
	std::ios_base::sync_with_stdio(false);

	if (dayNumber < 1) {
		ranAll = true;

		for (auto d = 1; d <= 12; d++) {
			const auto timerName = "day" + std::to_string(d);
			aoc2026::timing::start_timer(timerName);

			try {
				Day *day = nullptr;
				try {
					day = DayPicker::get_day(d);
					ranDays.insert(d);
				} catch (std::exception &e) {}

				day->run();

				std::cout << std::endl;
			} catch (std::exception &e) {}

			aoc2026::timing::stop_timer(timerName);
		}
	} else {
		try {
			Day *day = DayPicker::get_day(dayNumber);
			day->run();

			returnValue = 0;
		} catch (std::exception &e) {
			std::cerr << e.what() << std::endl;
			std::cerr << "unknown day " << dayNumber << ", terminating" << std::endl;
		}
	}

	aoc2026::timing::stop_timer();
	const auto duration = aoc2026::timing::get_duration();

	if (ranAll) {
		std::cout << "Runtime:" << std::endl;

		for (auto d = 1; d <= 12; d++) {
			if (ranDays.contains(d)) {
				const auto timerName = "day" + std::to_string(d);
				const auto dayDuration = aoc2026::timing::get_duration(timerName);
				std::cout << "   Day " << d << ": " << std::fixed << dayDuration << "s" << std::endl;
			}
		}

		std::cout << "   Total: " << std::fixed << duration << "s" << std::endl;
	} else {
		std::cout << std::endl << "Runtime: " << std::fixed << duration << "s" << std::endl;
	}

	return returnValue;
}
