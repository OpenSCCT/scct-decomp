// versus_counted_array_users.cpp -- ordinary callers of the destructors of an array with a count
//
// Compiled without /GL, as context for the log window. Retail calls the destructors of
// TArray<TCHAR> (0xc4e0) and FArray (0x45d0) from ordinary objects too, which keeps the object in
// ecx where exception clean-up passes it. The class names follow the log window's source.
typedef unsigned short TCHAR;

class FFreedArray {
public:
    ~FFreedArray();
};

template<class T> class TCountedArray : public FFreedArray {
public:
    ~TCountedArray();
};

void DestroyStorage(FFreedArray *Array)
{
    Array->~FFreedArray();
}

void DestroyCharacters(TCountedArray<TCHAR> *Array)
{
    Array->~TCountedArray();
}
