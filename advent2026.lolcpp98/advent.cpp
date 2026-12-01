#include "StdAfx.h"

#include <iostream>

#if _MSC_VER >= 1916 || !defined(_MSC_VER)
using namespace std;
#endif

int main(int argc, char* argv[])
{
	int dayNumber = -1;
	CDay* day;

	cout << "              ADVENT OF CODE" << endl;
	cout << "                    2026" << endl;
	cout << endl << endl;
	cout << "Day? ";
	cin >> dayNumber;
	cout << endl << endl;

	switch (dayNumber) {
	case 1:
		day = new CDay1();
		day->run();
		break;
	default:
		cerr << "unknown day " << dayNumber << ", terminating" << endl;
		getenter();
		return -1;
	}

	getenter();
	return 0;
}
