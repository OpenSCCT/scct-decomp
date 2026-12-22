// versus_text_array_users.cpp -- ordinary callers for the destructors a string runs
//
// Compiled without link-time code generation, as other retail objects that destroy strings are,
// so the destructors of the string and of its two parts keep their ordinary convention.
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

// Scaffolding for the link, not part of any unit.
void DestroyText(FArray *Array, TArray<TCHAR> *Characters, FString *Text)
{
    Array->~FArray();
    Characters->~TArray();
    Text->~FString();
}
void (*GTextArraysDestroyText)(FArray *, TArray<TCHAR> *, FString *) = &DestroyText;
