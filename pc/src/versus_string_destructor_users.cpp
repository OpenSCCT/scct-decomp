// versus_string_destructor_users.cpp -- ordinary callers of a string's three destructors
//
// Compiled without /GL. Retail calls the destructors of FString (0x48b0), TArray<TCHAR> (0xc4e0)
// and FArray (0x45d0) from ordinary objects too, which keeps the object in ecx where the
// exception clean-up of the /GL functions passes it.
typedef unsigned short TCHAR;

class FArray {
public:
    ~FArray();
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
};

class FString : public TArray<TCHAR> {
public:
    ~FString();
};

void DestroyStorage(FArray *Array) { Array->~FArray(); }
void DestroyCharacters(TArray<TCHAR> *Array) { Array->~TArray(); }
void DestroyText(FString *Text) { Text->~FString(); }
