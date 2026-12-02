#include <iostream>
#include "Day.h"
#include "DayPicker.h"
#include "helpers.h"

static void printHeader();

static int getDayNumber(int, char **);

static bool runDay(int, bool printError = true, bool doIndividualTimer = false);

int main(const int argc, char **argv) {
	printHeader();

	// Figure out what day(s) we're running
	const auto dayNumber = getDayNumber(argc, argv);

	// If the day was < 1, we're running everything. Gotta track a
	const auto ranAll = dayNumber < 1;
	std::set<int> ranDays;

	// Start a global timer. This is used to time a single run by itself
	// as well as getting a total timer for running all days.
	aoc2026::timing::start_timer();
	std::ios_base::sync_with_stdio(false);

	// Run the requested day, or all if that's what was wanted
	if (ranAll) {
		for (auto d = 1; d <= 12; d++) {
			if (runDay(d, false, true)) {
				ranDays.insert(d);
				std::cout << std::endl;
			}
		}
	} else {
		runDay(dayNumber);
	}

	// Stop the global timer and grab the total duration
	aoc2026::timing::stop_timer();
	const auto duration = aoc2026::timing::get_duration();

	// Print out duration(s)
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

	return 0;
}

static void printHeader() {
	// clang-format off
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
	// clang-format on
}

static int getDayNumber(const int argc, char **argv) {
	int dayNumber = -1;

	if (argc == 1) {
		std::cout << "Day? ";
		std::cin >> dayNumber;
		std::cout << std::endl << std::endl;
	} else {
		char *p;
		const long i = strtol(argv[1], &p, 10);
		dayNumber = static_cast<int>(i);
	}

	return dayNumber;
}

static bool runDay(const int dayNumber, const bool printError, const bool doIndividualTimer) {
	const auto timerName = "day" + std::to_string(dayNumber);
	bool dayRan = true;

	// Start the timer, if requested
	if (doIndividualTimer)
		aoc2026::timing::start_timer(timerName);

	try {
		Day *day = nullptr;

		try {
			day = DayPicker::get_day(dayNumber);
		} catch (std::exception &) {
			if (printError) {
				std::cerr << "error: unknown day " << dayNumber << ", terminating" << std::endl;
			}

			dayRan = false;
		}

		if (nullptr != day) {
			day->run();
		}
	} catch (std::exception &e) {
		std::cerr << "error: " << e.what() << std::endl;
	}

	// Stop the timer, if requested
	if (doIndividualTimer)
		aoc2026::timing::stop_timer(timerName);

	return dayRan;
}
