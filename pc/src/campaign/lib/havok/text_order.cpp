// text_order.cpp -- how two hkString compare
//
// The names in this file are invented.
#include "text_string.h"

// VIEW: part of hkString, to be joined with text_string.h
class hkComparableString {
public:
    int compareTo(const hkComparableString& other) const;
    hkBool operator==(const hkComparableString& other) const;

private:
    char* m_text;
};

// Less than 0, 0 or more than 0 for a text that comes before, equals or comes after the other one. An invented name.
int hkComparableString::compareTo(const hkComparableString& other) const
{
    const char* text = other.m_text;
    return hkString::compare(m_text, text);
}

// Whether two texts are the same. An invented name.
hkBool hkComparableString::operator==(const hkComparableString& other) const
{
    return compareTo(other) == 0;
}
