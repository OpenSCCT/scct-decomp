// versus_config_text_append_users.cpp -- ordinary callers of the string and array members of
// versus_config_text_append.h, linked in as context
//
// Compiled without /GL. Retail calls these members from ordinary code too, which holds them to
// the member convention. Never a unit of its own.
typedef int INT;
typedef unsigned short TCHAR;

class FArray {
public:
    ~FArray();
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    ~TArray();
};

class FString : public TArray<TCHAR> {
public:
    ~FString();
    FString &operator+=(const TCHAR *Str);
};

void UseText(FString *Text, const TCHAR *Str)
{
    Text->Add(1, sizeof(TCHAR));
    *Text += Str;
    Text->~FString();
}

void DestroyArray(TArray<TCHAR> *Array)
{
    Array->~TArray();
}

void DestroyStorage(FArray *Array)
{
    Array->~FArray();
}
