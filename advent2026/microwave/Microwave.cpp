#include "Microwave.h"
#include "../helpers.h"

#include <iostream>

[[nodiscard]] mw_value Microwave::value() const {
	return aoc2026::strtol(value_);
}

void Microwave::press(const std::string &input) {
	parse(input);

	// Saving this here to toss it into soruce control. This is the set of button presses shown on the page.
	//		parse(std::string("[3] [3] [bksp] [bksp] [1] [2] [3] [*11] [bksp] [bksp] [bksp] [1] [8] [/7] [/7] [bksp] [1] [0] [1] [1->8] [bksp] [bksp] [bksp] [0->8] [bksp] [1] [2] [3] [oct] [oct] [bksp] [bksp] [bksp] [2] [6] [bksp] [bksp] [bksp]"));
	// Expected output (with the debugging prints at the bottom):
	//		Initial() => 0
	//		Number(3, 0) => 3
	//		Number(3, 0) => 33
	//		Backspace(0, 0) => 3
	//		Backspace(0, 0) => 0
	//		Number(1, 0) => 1
	//		Number(2, 0) => 12
	//		Number(3, 0) => 123
	//		Multiply(11, 0) => 1353
	//		Backspace(0, 0) => 135
	//		Backspace(0, 0) => 13
	//		Backspace(0, 0) => 1
	//		Number(1, 0) => 11
	//		Number(8, 0) => 118
	//		Divide(7, 0) => 16
	//		Divide(7, 0) => 2
	//		Backspace(0, 0) => 0
	//		Number(1, 0) => 1
	//		Number(0, 0) => 10
	//		Number(1, 0) => 101
	//		Replace(1, 8) => 808
	//		Backspace(0, 0) => 80
	//		Backspace(0, 0) => 8
	//		Backspace(0, 0) => 0
	//		Replace(0, 8) => 8
	//		Backspace(0, 0) => 0
	//		Number(1, 0) => 1
	//		Number(2, 0) => 12
	//		Number(3, 0) => 123
	//		Octal(0, 0) => 173
	//		Octal(0, 0) => 255
	//		Backspace(0, 0) => 25
	//		Backspace(0, 0) => 2
	//		Backspace(0, 0) => 0
	//		Number(2, 0) => 2
	//		Number(6, 0) => 26
	//		Backspace(0, 0) => 2
	//		Backspace(0, 0) => 0
	//		Backspace(0, 0) => 0

	std::cout << "Initial() => " << value_ << std::endl;
	for (const auto &button: buttons_) {
		std::string operation = "Unknown";
		mw_value op1 = std::get<1>(button);
		mw_value op2 = std::get<2>(button);
		auto val = value();
		std::stringstream ss;

		switch (std::get<0>(button)) {
			case mw_button::Number:
				operation = "Number";

				if ("0" == value_) {
					value_ = std::to_string(op1);
				} else {
					value_ += std::to_string(op1);
				}

				break;
			case mw_button::Multiply:
				operation = "Multiply";

				val *= op1;
				value_ = std::to_string(val);

				break;
			case mw_button::Divide:
				operation = "Divide";

				val /= op1;
				value_ = std::to_string(val);

				break;
			case mw_button::Replace:
				operation = "Replace";

				value_ = aoc2026::replace_all(value_, std::to_string(op1), std::to_string(op2));

				break;
			case mw_button::Octal:
				operation = "Octal";

				ss << std::oct << aoc2026::strtol(value_);
				value_ = ss.str();

				break;
			case mw_button::Backspace:
				operation = "Backspace";

				value_ = value_.substr(0, value_.length() - 1);
				if (value_.empty()) {
					value_ = "0";
				}

				break;
			default:
				operation = "Unknown";

				std::cerr << "unknown operation: " << input << std::endl;

				break;
		}

		std::cout << operation << "(" << std::to_string(std::get<1>(button)) << ", "
				  << std::to_string(std::get<2>(button)) << ") => " << value_ << std::endl;
	}

	std::cout << std::endl;
}

void Microwave::parse(const std::string &input) {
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