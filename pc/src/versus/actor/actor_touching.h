// actor_touching.h -- the array of actors an actor touches
#ifndef VERSUS_ACTOR_ACTOR_TOUCHING_H
#define VERSUS_ACTOR_ACTOR_TOUCHING_H

#include "actor_members.h"

// AActor::Touching with the array methods its users need. The class and its name are invented.
// FAKEMATCH: these are methods of TArray<AActor *> itself; Touching is a plain TArray<AActor *>
// and is cast to this class to reach them.
class FTouchingArray : public TArray<AActor *> {
public:
    AActor *operator()(INT Index) const { return ((AActor **)Data)[Index]; }
    INT Add(INT Count, INT ElementSize);    // the engine's FArray::Add
    INT AddItem(AActor *const &Item)
    {
        INT Index = FArray::Add(1, sizeof(AActor *));
        ((AActor **)Data)[Index] = Item;
        return Index;
    }
    UBOOL ContainsItem(AActor *const &Item) const
    {
        for (INT Index = 0; Index < ArrayNum; Index++) {
            if (((AActor **)Data)[Index] == Item)
                return 1;
        }
        return 0;
    }
    __declspec(noinline) INT RemoveItem(AActor *const &Item)
    {
        INT OriginalNum = ArrayNum;
        for (INT Index = 0; Index < ArrayNum; Index++) {
            if (((AActor **)Data)[Index] == Item)
                FArray::Remove(Index--, 1, sizeof(AActor *));
        }
        return OriginalNum - ArrayNum;
    }
};
inline FTouchingArray &Touched(AActor *Actor) { return (FTouchingArray &)Actor->Touching; }

#endif
