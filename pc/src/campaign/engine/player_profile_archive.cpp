// player_profile_archive.cpp -- how the arrays of a profile are stored
//
// The names of the two structures are invented.
#include "player_profile_views.h"
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"

// operator<< -- a saved game: its name, its map and its difficulty
inline FArchive &operator<<(FArchive &Ar, FSavedGame &Game)
{
    Ar << Game.Name << Game.MapId << Game.Difficulty;
    return Ar;
}

// operator<< -- a dynamic array: the number of its entries in one to five bytes and then the entries
// VIEW: the form of core/array_archive.h with assertions. The compiler calls the operators of an entry
// while it loads and expands them while it saves, which shows that assertions stood in front of the calls.
template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array)
{
    Ar.CountBytes(Array.ArrayNum * sizeof(T), Array.ArrayMax * sizeof(T));
    if (Ar.IsLoading()) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        check(NewNum >= 0);
        check(Array.Num() >= 0);
        Array.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++) {
            check(Array.Num() == i);
            check(Array.Num() < NewNum);
            Ar << *new(Array) T;
        }
    } else {
        Ar << *(FCompactIndex *)&Array.ArrayNum;
        for (INT i = 0; i < Array.ArrayNum; i++) {
            Ar << Array(i);
        }
    }
    return Ar;
}

template FArchive &operator<<(FArchive &Ar, TArray<FMapResult> &Results);
template FArchive &operator<<(FArchive &Ar, TArray<FSavedGame> &Games);
