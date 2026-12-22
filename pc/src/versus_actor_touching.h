// versus_actor_touching.h -- the array of actors an actor touches
#ifndef VERSUS_ACTOR_TOUCHING_H
#define VERSUS_ACTOR_TOUCHING_H

#include "versus_actor_members.h"

// The array of actors an actor touches.
class FTouchingArray : public TArray<AActor *> {
public:
    AActor *operator()(INT Index) const { return ((AActor **)Data)[Index]; }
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
                Remove(Index--, 1, sizeof(AActor *));
        }
        return OriginalNum - ArrayNum;
    }
};
inline FTouchingArray &Touched(AActor *Actor) { return (FTouchingArray &)Actor->Touching; }

#endif
