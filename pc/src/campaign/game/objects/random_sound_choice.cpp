// random_sound_choice.cpp -- UERandomSoundEvent::execGetRandom
// The name comes from the native table of the class.

#include "../../math/app_math.h"
#include "../../script/script_frame.h"
#include "random_sound_event.h"

// Any index of a list. The name is invented.
static inline INT RandomIndex(const TArray<USound *> &List)
{
    FLOAT Random = appFrand();
    INT Count = List.Num();
    INT Index = Count * Random;
    if (Index == Count)
        Index--;
    return Index;
}

// UERandomSoundEvent::execGetRandom (0x307190) -- script native. Chooses one of the sounds. In a bingo every sound comes
// once before one comes again.
void UERandomSoundEvent::execGetRandom(FFrame &Stack, void *const Result)
{
    P_FINISH;

    INT Index = RandomIndex(sounds);
    if (RandomBingo) {
        while (Played & (1 << Index))
            Index = RandomIndex(sounds);
        Played |= 1 << Index;
        if (Played == (1 << sounds.Num()) - 1)
            Played = 0;
    } else if (DontAllowConsecutivePlay) {
        while (LastPlayed == Index)
            Index = RandomIndex(sounds);
    }
    LastPlayed = Index;
    *(INT *)Result = Index;
}
