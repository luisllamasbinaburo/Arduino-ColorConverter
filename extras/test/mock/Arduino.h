// Minimal host-side Arduino mock: just enough to compile ColorConverter on a PC.
#pragma once
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <string>

class String
{
public:
	String() {}
	String(const char *c) : s(c ? c : "") {}
	String &operator=(const char *c) { s = c ? c : ""; return *this; }
	const char *c_str() const { return s.c_str(); }
	unsigned int length() const { return static_cast<unsigned int>(s.size()); }
	bool operator==(const char *c) const { return s == c; }

private:
	std::string s;
};
