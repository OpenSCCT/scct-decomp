// map_list_manager_names_match.cpp -- FMapListManager::NamesMatch

#include "../build.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);

// Case-insensitive compare of equal-length names where '*' matches any one character.
class FMapListManager
{
public:
    bool NamesMatch(const TCHAR *A, const TCHAR *B);
};

bool FMapListManager::NamesMatch(const TCHAR *A, const TCHAR *B)
{
    INT Len = (INT)wcslen(A);
    if (Len != (INT)wcslen(B))
        return false;
    for (INT i = 0; i < Len; i++) {
        TCHAR CA = *A++;
        TCHAR CB = *B++;
        if (CA == '*' || CB == '*')
            continue;
        if (CA >= 'a' && CA <= 'z') CA += 'A' - 'a';
        if (CB >= 'a' && CB <= 'z') CB += 'A' - 'a';
        if (CA != CB)
            return false;
    }
    return true;
}

bool Driver_e3130(FMapListManager *O, const TCHAR *A, const TCHAR *B) { return O->NamesMatch(A, B); }
