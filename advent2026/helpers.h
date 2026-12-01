#ifndef ADVENT2026_HELPERS_H
#define ADVENT2026_HELPERS_H

#include <fstream>
#include <iostream>
#include <list>
#include <string>

inline void get_enter() {
    std::string s;

    std::cout << "Press enter to quit...";
    std::getline(std::cin, s);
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
        std::cerr << "error: unable to open \"" << filename << "\" for reading" << std::endl;
    }

    return results;
}

#endif //ADVENT2026_HELPERS_H
