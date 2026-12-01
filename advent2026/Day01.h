#ifndef ADVENT2026_DAY01_H
#define ADVENT2026_DAY01_H
#include <map>

#include "Day.h"

class Day01 : public Day {
public:
    Day01() : Day("Day01") {}
protected:
    std::string partA(const std::list<std::string> &input) override {
        long result = 1;
        auto sorted_pairs = get_sorted_pairs(input);

        for (auto i = 0; i < 3; i++) {
            const auto [container_id, count] = sorted_pairs.back();
            result *= strtol(container_id.c_str(), nullptr, 10);
            sorted_pairs.pop_back();
        }

        return std::to_string(result);
    }

    std::string partB(const std::list<std::string> &input) override {
        long result = 1;

        auto sorted_pairs = get_sorted_pairs(input);
        std::ranges::reverse(sorted_pairs);

        for (auto i = 0; i < 3; i++) {
            const auto [container_id, count] = sorted_pairs.back();
            result *= strtol(container_id.c_str(), nullptr, 10);
            sorted_pairs.pop_back();
        }

        return std::to_string(result);
    }

    static std::vector<std::pair<std::string, long>> get_sorted_pairs(const std::list<std::string> &input) {
        std::map<std::string, long> map;

        for (const auto& line : input) {
            if (map.contains(line)) {
                map[line] = map[line] + 1;
            } else {
                map[line] = 1;
            }
        }

        return sort_map_by_value<std::string, long>(map);
    }
};

#endif //ADVENT2026_DAY01_H
