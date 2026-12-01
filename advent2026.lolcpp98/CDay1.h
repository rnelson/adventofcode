#include "StdAfx.h"

class CDay1 : public CDay {
public:
	void run() {
		cout << "This is day 1!" << endl;

		list<string> input = readFile("Day01.txt");
	}
};