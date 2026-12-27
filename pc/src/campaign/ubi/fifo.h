// fifo.h -- the ubi.com library's queue of bytes

#ifndef CAMPAIGN_UBI_FIFO_H
#define CAMPAIGN_UBI_FIFO_H

#include "pointer_list.h"

// The names of the two classes come from the type information; those of the members are invented.
// clMemoryElement: a block of the queue, filled from its start and emptied from there too.
class clMemoryElement : public virtual ExtAlloc::OverrideAllocOperators {
public:
    enum { Capacity = 0x800 };

    clMemoryElement()
        : ReadPosition( 0 )
        , WritePosition( 0 )
    {
    }

    char Data[Capacity];
    int ReadPosition;
    int WritePosition;
};

class clFifo : public clPointerList<clMemoryElement*> {
public:
    clFifo();
    virtual ~clFifo();

    bool Write( const char* Source, int Size );
    bool Read( int Size, char* Target );
    bool Peek( int Size, char* Target ) const;
    bool Clear();
    bool Save( const char* FileName );
    bool Load( const char* FileName );

    // HasRoom: whether the queue holds no more than it should.
    bool HasRoom() const
    {
        return Used <= Limit;
    }

    int Used;
    int Limit;
};

#endif
