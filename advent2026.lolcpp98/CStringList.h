#pragma once

#if _MSC_VER >= 1916 || !defined(_MSC_VER)
#include <string>
#else
#include <string.h>
#endif // _MSC_VER >= 1916 || !defined(_MSC_VER)

class CString {
public:
#if _MSC_VER >= 1916 || !defined(_MSC_VER)
	std::string value;
#else
	string value;
#endif // _MSC_VER >= 1916 || !defined(_MSC_VER)

	CString *next;
	CString *prev;

	~CString() {
		delete next;
		delete prev;

		next = NULL;
		prev = NULL;
	}
};

class CStringList {
public:
	CString *head = NULL;

	CStringList() {
		head = NULL;
		tail = NULL;

	~CStringList() {
		delete head;
		head = NULL;
	}

	void append(CString &item) {
		if (head == NULL && tail == NULL) {
			head->next = item;
			head = item;
			tail = item;
		} else {
			tail->next = item;
			tail = item;
		}
	}

private:
	CString *tail;
};