#ifndef ADVENT2026_MICROWAVE_H
#define ADVENT2026_MICROWAVE_H
#include <regex>

using mw_value = long long;
enum class mw_button { None, Number, Multiply, Divide, Replace, Octal, Backspace };

class Microwave {
public:
	void press(const std::string &input);
	[[nodiscard]] mw_value value() const;

private:
	std::string value_ = "0";
	std::vector<std::tuple<mw_button, mw_value, mw_value>> buttons_;
	std::vector<std::string> tokens_;

	void parse(const std::string &input);
};


#endif // ADVENT2026_MICROWAVE_H
