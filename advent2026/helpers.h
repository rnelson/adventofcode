#ifndef ADVENT2026_HELPERS_H
#define ADVENT2026_HELPERS_H

#include <algorithm>
#include <chrono>
#include <fstream>
#include <iostream>
#include <list>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace aoc2026 {
	inline void get_enter() {
		std::string s;

		std::cout << "Press enter to quit...";
		std::getline(std::cin, s);
	}

	inline std::string get_unique_characters(const std::string &input) {
		std::set<char> chars;
		for (auto &ch: input) {
			chars.insert(ch);
		}

		std::string result;
		for (const auto ch: chars) {
			result += ch;
		}

		return result;
	}

	inline std::list<std::string> read_file(const std::string &filename) {
		std::list<std::string> results;

		if (std::ifstream f(filename); f.is_open()) {
			std::string line;
			while (std::getline(f, line)) {
				results.push_back(line);
			}

			f.close();
		} else {
			throw std::runtime_error("unable to open \"" + filename + "\" for reading");
		}

		return results;
	}

	template<class TKey, class TValue>
	std::vector<std::pair<TKey, TValue>> sort_map_by_value(std::map<TKey, TValue> &map) {
		std::vector<std::pair<TKey, TValue> > result;

		struct {
			bool operator()(std::pair<TKey, TValue> &a, std::pair<TKey, TValue> &b) { return a.second < b.second; }
		} cmp;

		for (auto it: map) {
			result.push_back(it);
		}

		std::sort(result.begin(), result.end(), cmp);
		return result;
	}

	static std::chrono::time_point<std::chrono::steady_clock> _timer_start, _timer_end;

	static void start_timer() {
		_timer_start = std::chrono::high_resolution_clock::now();
	}

	static double stop_timer() {
		_timer_end = std::chrono::high_resolution_clock::now();
		const auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(_timer_end - _timer_start) * 1e-9;
		return duration.count();
	}
}

#endif //ADVENT2026_HELPERS_H
