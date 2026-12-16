#pragma once
#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;

// ---------------------------------------------------------------
//  Input.h : all keyboard input is read one whole line at a time,
//  so letters, blank lines or "3abc" can never break a menu.
// ---------------------------------------------------------------

// one line with leading/trailing spaces removed
inline string readLine() {
    string line;
    if (!getline(cin, line)) {          // input was closed (Ctrl+Z / Ctrl+D)
        cout << "\nInput closed. Goodbye.\n";
        exit(0);
    }
    size_t a = line.find_first_not_of(" \t\r");
    if (a == string::npos) return "";
    size_t b = line.find_last_not_of(" \t\r");
    return line.substr(a, b - a + 1);
}

// keeps asking until the whole line is a number
inline int readInt() {
    while (true) {
        string s = readLine();
        size_t i = (!s.empty() && s[0] == '-') ? 1 : 0;
        bool ok = s.size() > i && s.size() - i <= 8;
        for (size_t k = i; ok && k < s.size(); k++)
            if (s[k] < '0' || s[k] > '9') ok = false;
        if (ok) return atoi(s.c_str());
        cout << "Please enter a number: ";
    }
}
