#ifndef ADVENT2026_DAY04_H
#define ADVENT2026_DAY04_H
#include <regex>
#include "Day.h"


using mw_value = long long;
enum class mw_button { None, Number, Multiply, Divide, Replace, Octal, Backspace };

class Microwave {
public:
	[[nodiscard]] mw_value value() const { return value_; }

	void press(const std::string &input) {
		parse(input);

		/*
		std::cout << input << std::endl;
		for (const auto &token: tokens_) {
			std::cout << "  token: " << token << std::endl;
		}
		*/

		for (const auto &button: buttons_) {
			std::string operation = "Unknown";
			switch (std::get<0>(button)) {
				case mw_button::Number:
					operation = "Number";
					break;
				case mw_button::Multiply:
					operation = "Multiply";
					break;
				case mw_button::Divide:
					operation = "Divide";
					break;
				case mw_button::Replace:
					operation = "Replace";
					break;
				case mw_button::Octal:
					operation = "Octal";
					break;
				case mw_button::Backspace:
					operation = "Backspace";
					break;
				default:
					operation = "Unknown";
					break;
			}
			std::cout << operation << "(" << std::to_string(std::get<1>(button)) << ", "
					  << std::to_string(std::get<2>(button)) << ")" << std::endl;
		}

		std::cout << std::endl;
	}

private:
	mw_value value_ = 0;
	std::vector<std::tuple<mw_button, mw_value, mw_value>> buttons_;
	std::vector<std::string> tokens_;

	void parse(const std::string &input) {
		auto button = mw_button::None;
		mw_value op1 = 0;
		mw_value op2 = 0;

		const std::regex buttonRegex_(R"(((\[)((bksp)|(oct)|(?:(\d+)|(\*)(\d+)|(\/)(\d+))|(\d+)(-\>)(\d+))(\]))+\w*)");
		const auto rBegin = std::sregex_iterator(input.begin(), input.end(), buttonRegex_);
		const auto rEnd = std::sregex_iterator();

		for (std::sregex_iterator i = rBegin; i != rEnd; ++i) {
			const std::smatch &match = *i;
			std::string match_str = match.str();

			for (std::size_t subMatch{2}; subMatch < match.size(); ++subMatch) {
				if (match[subMatch].length() > 0) {
					tokens_.emplace_back(match[subMatch]);

					// std::cout << "t:" << match[subMatch] << std::endl;

					if ("[" == match[subMatch]) {
						button = mw_button::None;
						op1 = 0;
						op2 = 0;
					} else if ("]" == match[subMatch]) {
						buttons_.emplace_back(button, op1, op2);
						++subMatch;
					} else if ("oct" == match[subMatch]) {
						button = mw_button::Octal;
					} else if ("bksp" == match[subMatch]) {
						button = mw_button::Backspace;
					} else if ("*" == match[subMatch]) {
						button = mw_button::Multiply;
						op1 = aoc2026::strtol(match[subMatch + 1]);
						++subMatch;
					} else if ("/" == match[subMatch]) {
						button = mw_button::Divide;
						op1 = aoc2026::strtol(match[subMatch + 1]);
						++subMatch;
					} else if ("->" == match[subMatch + 1]) {
						button = mw_button::Replace;
						op1 = aoc2026::strtol(match[subMatch]);
						op2 = aoc2026::strtol(match[subMatch + 2]);
						++subMatch;
						++subMatch;
					} else {
						button = mw_button::Number;
						op1 = aoc2026::strtol(match[subMatch]);
						++subMatch;
					}
				}
			}
		}
	}
};

class Day05 : public Day {
public:
	Day05() : Day("Day05") {}

protected:
	std::string partA(const std::list<std::string> &input) override {
		Microwave mw;

		std::string result;

		for (const auto &line: input) {
			result += line;
			mw.press(line);
		}

		return result;
	}

	std::string partB(const std::list<std::string> &input) override {
		std::string result;

		for (const auto &line: input) {
			result += line;
		}

		return result;
	}
};

#endif // ADVENT2026_DAY04_H
