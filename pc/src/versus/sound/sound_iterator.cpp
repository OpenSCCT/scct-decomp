// sound_iterator.cpp -- the constructor of the iterator over all sounds
//
// Compiled without optimisation, as sound/sound_destroy.cpp, which holds the other members.
#include "sound_destroy.h"

#pragma optimize("", off)

// FAKEMATCH: the original is TObjectIterator<USound>. Its frame holds four slots that nothing uses,
// for the locals of operator++. The class is a stand-in, so that the constructor can name them.
class FSoundIterator : public FObjectIteratorBase {
public:
    FSoundIterator();
    FSoundIterator &operator++();
};

FSoundIterator::FSoundIterator()
{
    DWORD    Skip;
    INT      Num;
    UObject *Obj;
    UObject *Cls;
    TArray<UObject *> *Source = GetObjectArray();
    Init(Source, -1);
    ++*this;
}
