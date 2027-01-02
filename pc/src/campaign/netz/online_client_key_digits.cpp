// online_client_key_digits.cpp -- one hexadecimal digit of the CD key as a number
//
// All names are invented.
#include "online_client.h"

// COnlineClient::ParseHexDigit: the value of the first one-byte character, 0 for any other
// character.
INT COnlineClient::ParseHexDigit(const char *Text)
{
    if (strncmp(Text, "0", 1) == 0) {
        return 0;
    }
    if (strncmp(Text, "1", 1) == 0) {
        return 1;
    }
    if (strncmp(Text, "2", 1) == 0) {
        return 2;
    }
    if (strncmp(Text, "3", 1) == 0) {
        return 3;
    }
    if (strncmp(Text, "4", 1) == 0) {
        return 4;
    }
    if (strncmp(Text, "5", 1) == 0) {
        return 5;
    }
    if (strncmp(Text, "6", 1) == 0) {
        return 6;
    }
    if (strncmp(Text, "7", 1) == 0) {
        return 7;
    }
    if (strncmp(Text, "8", 1) == 0) {
        return 8;
    }
    if (strncmp(Text, "9", 1) == 0) {
        return 9;
    }
    if (strncmp(Text, "a", 1) == 0) {
        return 10;
    }
    if (strncmp(Text, "b", 1) == 0) {
        return 11;
    }
    if (strncmp(Text, "c", 1) == 0) {
        return 12;
    }
    if (strncmp(Text, "d", 1) == 0) {
        return 13;
    }
    if (strncmp(Text, "e", 1) == 0) {
        return 14;
    }
    if (strncmp(Text, "f", 1) == 0) {
        return 15;
    }
    if (strncmp(Text, "A", 1) == 0) {
        return 10;
    }
    if (strncmp(Text, "B", 1) == 0) {
        return 11;
    }
    if (strncmp(Text, "C", 1) == 0) {
        return 12;
    }
    if (strncmp(Text, "D", 1) == 0) {
        return 13;
    }
    if (strncmp(Text, "E", 1) == 0) {
        return 14;
    }
    if (strncmp(Text, "F", 1) == 0) {
        return 15;
    }
    return 0;
}

// COnlineClient::ParseHexDigit: the value of the first wide character, 0 for any other
// character.
INT COnlineClient::ParseHexDigit(const TCHAR *Text)
{
    if (appStrncmp(Text, L"0", 1) == 0) {
        return 0;
    }
    if (appStrncmp(Text, L"1", 1) == 0) {
        return 1;
    }
    if (appStrncmp(Text, L"2", 1) == 0) {
        return 2;
    }
    if (appStrncmp(Text, L"3", 1) == 0) {
        return 3;
    }
    if (appStrncmp(Text, L"4", 1) == 0) {
        return 4;
    }
    if (appStrncmp(Text, L"5", 1) == 0) {
        return 5;
    }
    if (appStrncmp(Text, L"6", 1) == 0) {
        return 6;
    }
    if (appStrncmp(Text, L"7", 1) == 0) {
        return 7;
    }
    if (appStrncmp(Text, L"8", 1) == 0) {
        return 8;
    }
    if (appStrncmp(Text, L"9", 1) == 0) {
        return 9;
    }
    if (appStrncmp(Text, L"a", 1) == 0) {
        return 10;
    }
    if (appStrncmp(Text, L"b", 1) == 0) {
        return 11;
    }
    if (appStrncmp(Text, L"c", 1) == 0) {
        return 12;
    }
    if (appStrncmp(Text, L"d", 1) == 0) {
        return 13;
    }
    if (appStrncmp(Text, L"e", 1) == 0) {
        return 14;
    }
    if (appStrncmp(Text, L"f", 1) == 0) {
        return 15;
    }
    if (appStrncmp(Text, L"A", 1) == 0) {
        return 10;
    }
    if (appStrncmp(Text, L"B", 1) == 0) {
        return 11;
    }
    if (appStrncmp(Text, L"C", 1) == 0) {
        return 12;
    }
    if (appStrncmp(Text, L"D", 1) == 0) {
        return 13;
    }
    if (appStrncmp(Text, L"E", 1) == 0) {
        return 14;
    }
    if (appStrncmp(Text, L"F", 1) == 0) {
        return 15;
    }
    return 0;
}
