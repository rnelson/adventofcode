#pragma once
#include "StdAfx.h"

#if _MSC_VER >= 1916 || !defined(_MSC_VER)
#include <iostream>

inline void getenter() {
	std::string s;

	std::cout << "Press enter to quit...";
	std::getline(std::cin, s);
}
#else
#include <conio.h>

inline void getenter() {
	cout << "Press enter to quit...";
	cout << flush;
	getch();
}
#endif // _MSC_VER >= 1916 || !defined(_MSC_VER)
