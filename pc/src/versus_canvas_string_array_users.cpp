// versus_canvas_string_array_users.cpp -- an ordinary caller of FString, linked in
//
// Compiled without /GL. Retail has such callers too; one holds the class to the ordinary
// member convention when everything else is generated at link time.

typedef unsigned short TCHAR;

class FString {
public:
    FString(const TCHAR *In);
    FString &operator=(const FString &Other);
    static FString __cdecl Printf(const TCHAR *Format, ...);
    ~FString();

    void *Data;
    int ArrayNum;
    int ArrayMax;
};

void UseStrings(const TCHAR *Text)
{
    FString First(Text);
    First = FString::Printf(Text, 0);
}
