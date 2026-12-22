// versus_url_string_users.cpp -- an ordinary caller of FString, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold a function to the
// ordinary member convention when everything else is generated at link time.

typedef unsigned short TCHAR;

class FString {
public:
    FString(const FString &Other);
    FString(const TCHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator+=(const TCHAR *Str);
    unsigned long operator!=(const FString &Other) const;
    static FString __cdecl Printf(const TCHAR *Format, ...);

    void *Data;
    int ArrayNum;
    int ArrayMax;
};

void UseString(const FString &Other, const TCHAR *Text)
{
    FString First(Other);
    FString Second(Text);
    First = Second;
    if (First != Other)
        First += Text;
    First = FString::Printf(Text, 0);
}
