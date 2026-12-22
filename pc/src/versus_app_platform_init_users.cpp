// versus_app_platform_init_users.cpp -- ordinary callers of the start-up helpers, as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold each helper to its
// ordinary convention when everything else is generated at link time.
#include "versus_build.h"
#include "unreal_types.h"

enum EName { NAME_None = 0 };

class FName {
public:
    FName(EName Name);

    INT Index;
};

template<class T>
class TArray {
public:
    ~TArray();

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FString : public TArray<TCHAR> {
public:
    ~FString();
    const TCHAR *operator*() const;
};

INT appRound(FLOAT Value);
FLOAT appSqrt(FLOAT Value);
DOUBLE Min(DOUBLE A, DOUBLE B);

INT UseHelpers(EName First, EName Second, FLOAT Value, DOUBLE Limit,
               const FString &Text)
{
    FName A(First);
    FName B(Second);
    return A.Index + B.Index + **Text + appRound(Value) + appRound(appSqrt(Value)) +
           (INT)Min(appSqrt(Value * 2.0f), Limit);
}

void DestroyText(FString *Text)
{
    Text->~FString();
}

void DestroyCharacters(TArray<TCHAR> *Characters)
{
    Characters->~TArray<TCHAR>();
}
