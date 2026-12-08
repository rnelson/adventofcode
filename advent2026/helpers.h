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
	[[nodiscard]] inline std::string combine(const std::vector<std::string> &bits, const char *glue = " ") {
		std::string result;

		for (const auto& bit: bits) {
			result += bit;
			result += glue;
		}

		return result;
	}

	template<typename T>
	[[nodiscard]] std::vector<std::vector<T>> get_permutations(const std::vector<T> &input) {
		const auto fullVectorSize = input.size();
		std::vector<bool> buff(fullVectorSize);
		std::vector<std::vector<T>> result;

		for (auto r{0}; r <= fullVectorSize; r++) {
			std::fill(buff.begin() + r, buff.end(), true);

			do {
				std::vector<T> perm;

				for (auto i{0}; i < fullVectorSize; i++) {
					if (buff[i] == false) {
						perm.push_back(input[i]);
					}
				}

				result.push_back(perm);
			} while (std::ranges::next_permutation(buff).found);

			std::ranges::fill(buff, false);
		}

		return result;
	}

	template<typename T>
	std::vector<std::vector<T>> get_permutations(const std::list<T> &input) {
		std::vector<T> vectorInput;
		vectorInput.append_range(input);

		return get_permutations(vectorInput);
	}

	inline void get_enter() {
		std::string s;

		std::cout << "Press enter to quit...";
		std::getline(std::cin, s);
	}

	inline std::set<char> get_unique_characters_set(const std::string &input) {
		std::set<char> chars;
		for (auto &ch: input) {
			chars.insert(ch);
		}

		return chars;
	}

	inline std::string get_unique_characters(const std::string &input) {
		const auto chars = get_unique_characters_set(input);

		std::string result;
		for (const auto ch: chars) {
			result += ch;
		}

		return result;
	}

	template <typename T>
	[[nodiscard]] std::vector<T> list_to_vector(const std::list<std::string> &input) {
		std::vector<T> result;

		for (const auto &item: input) {
			result.emplace_back(item);
		}

		return result;
	}

	[[nodiscard]] inline std::vector<std::string> split_string(const std::string &input) {
		std::vector<std::string> result;
		std::stringstream ss(input);
		std::string field;
		char ws_delim;

		ss >> std::noskipws;

		while (true) {
			if (ss >> field) {
				result.push_back(field);
			} else if (ss.eof()) {
				break;
			} else {
				result.emplace_back();
			}

			ss.clear();
			ss >> ws_delim;
		}

		return result;
	}

	inline long strtol(const std::string &input, int radix = 10) { return ::strtol(input.c_str(), nullptr, radix); }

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

	inline std::string replace_all(const std::string &input, const std::string &search, const std::string &replace) {
		std::string result = input;

		std::string::size_type position = 0;
		while ((position = input.find(search, position)) != std::string::npos) {
			result.replace(position, search.length(), replace);
			position += replace.length();
		}

		return result;
	}

	template<class TKey, class TValue>
	std::vector<std::pair<TKey, TValue>> sort_map_by_value(std::map<TKey, TValue> &map) {
		std::vector<std::pair<TKey, TValue>> result;

		struct {
			bool operator()(std::pair<TKey, TValue> &a, std::pair<TKey, TValue> &b) { return a.second < b.second; }
		} cmp;

		for (auto it: map) {
			result.push_back(it);
		}

		std::sort(result.begin(), result.end(), cmp);
		return result;
	}

	namespace timing {
		static std::map<std::string, std::chrono::time_point<std::chrono::steady_clock>> _timers;
		const static auto DEFAULT_TIMER_NAME = std::string("__default__");
		const static auto START_SUFFIX = std::string("__start");
		const static auto STOP_SUFFIX = std::string("__stop");

		static void _add_timer(const std::string &name, const std::string &suffix) {
			auto timer = std::chrono::steady_clock::now();
			_timers.insert_or_assign(name + suffix, timer);
		}

		static void start_timer(const std::string &name) { _add_timer(name, START_SUFFIX); }

		static void start_timer() { start_timer(DEFAULT_TIMER_NAME); }

		static void stop_timer(const std::string &name) { _add_timer(name, STOP_SUFFIX); }

		static void stop_timer() { stop_timer(DEFAULT_TIMER_NAME); }

		static double get_duration(const std::string &name) {
			const auto startTimer = _timers[name + START_SUFFIX];
			const auto endTimer = _timers[name + STOP_SUFFIX];

			const auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(endTimer - startTimer) * 1e-9;
			return duration.count();
		}

		static double get_duration() { return get_duration(DEFAULT_TIMER_NAME); }
	} // namespace timing
} // namespace aoc2026

#endif // ADVENT2026_HELPERS_H
