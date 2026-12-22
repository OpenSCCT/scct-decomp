// versus_package_file_search_users.cpp -- ordinary callers of the array destructors, as context
//
// Compiled without /GL. Retail calls these destructors from ordinary code too, which leaves the
// object in ecx where the exception clean-up of versus_package_file_search.cpp passes it. Frozen:
// the unit of that file depends on this one.
#include "versus_build.h"
#include "unreal_types.h"

class FArray {
public:
    ~FArray();
};

template <class T> class TArray : public FArray {
public:
    ~TArray();
};

class FString;

void DestroyStorage(FArray *Array) { Array->~FArray(); }
void DestroyText(TArray<TCHAR> *Array) { Array->~TArray(); }
void DestroyStrings(TArray<FString> *Array) { Array->~TArray(); }
