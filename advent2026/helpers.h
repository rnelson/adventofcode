#pragma once
#include "StdAfx.h"
#include "CStringList.h"

#if _MSC_VER >= 1916 || !defined(_MSC_VER)
#include <fstream>
#include <iostream>

void getenter() {
	std::string s;

	std::cout << "Press enter to quit...";
	std::getline(std::cin, s);
}

CStringList readFile(std::string filename) {
	CStringList results;
	std::ifstream f(filename);
	std::string line;

	if (f.is_open()) {
		while (getline(f, line)) {
			results.append(line);
		}

		f.close();
	} else {
		std::cerr << "error: unable to open \"" << filename << "\" for reading" << std::endl;
	}

	return results;
}
#else
#include <conio.h>
#include <fstream.h>

void getenter() {
	cout << "Press enter to quit...";
	cout << flush;
	getch();
}

CStringList readFile(string filename) {
	CStringList results;
	ifstream f(filename);
	string line;

	if (f.is_open()) {
		while (getline(f, line)) {
			results.append(line);
		}

		f.close();
	} else {
		cerr << "error: unable to open \"" << filename << "\" for reading" << endl;
	}

	return results;
}
#endif // _MSC_VER >= 1916 || !defined(_MSC_VER)

/*
std::list<std::string> readFile(std::string filename) {
	std::list<std::string> results;
	std::ifstream f(filename);
	std::string line;

	if (f.is_open()) {
		while (getline(f, line)) {
			results.push_back(line);
		}

		f.close();
	} else {
		std::cerr << "error: unable to open \"" << filename << "\" for reading" << std::endl;
	}

	return results;
}
*/