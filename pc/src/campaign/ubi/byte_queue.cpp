// byte_queue.cpp -- the ubi.com library's queue of bytes, kept in blocks of 2 KB
#include <stdio.h>
#include "fifo.h"

extern "C" void* __cdecl memcpy( void* Target, const void* Source, size_t Size );
#pragma intrinsic( memcpy )

// clFifo::clFifo
clFifo::clFifo()
{
    Used = 0;
    Limit = 0x7fffffff;
}

// clFifo::Clear
bool clFifo::Clear()
{
    RemoveAll();
    Used = 0;
    return true;
}

// clFifo::~clFifo
clFifo::~clFifo()
{
}

// clFifo::Write: fills the last block, then as many new ones as it takes.
bool clFifo::Write( const char* Source, int Size )
{
    if ( Used > Limit ) {
        return false;
    }

    int Left = Size;

    while ( Left != 0 ) {
        int Done = Size - Left;

        if ( !empty() ) {
            clMemoryElement* Last = back();
            int Count = clMemoryElement::Capacity - Last->WritePosition;

            if ( Count > Left ) {
                Count = Left;
            }

            memcpy( Last->Data + Last->WritePosition, Source + Done, Count );
            Left -= Count;
            Last->WritePosition += Count;
        }
        if ( Left == 0 ) {
            break;
        }
        push_back( new clMemoryElement );
    }
    Used += Size;
    return true;
}

// clFifo::Read: takes bytes out, freeing each block that is empty.
bool clFifo::Read( int Size, char* Target )
{
    if ( Size <= Used ) {
        int Left = Size;

        while ( Left != 0 && !empty() ) {
            int Done = Size - Left;
            clMemoryElement* First = front();
            int Count = First->WritePosition - First->ReadPosition;

            if ( Count > Left ) {
                Count = Left;
            }
            memcpy( Target + Done, First->Data + First->ReadPosition, Count );
            Left -= Count;
            First->ReadPosition += Count;
            if ( front()->ReadPosition == front()->WritePosition ) {
                Erase( begin() );
            }
        }
        Used += Left - Size;
        return true;
    }
    return false;
}

// clFifo::Peek: copies bytes without taking them out.
bool clFifo::Peek( int Size, char* Target ) const
{
    int Left = Size;

    for ( const_iterator Position = begin(); Position != end() && Left != 0; ++Position ) {
        int Done = Size - Left;
        clMemoryElement* Block = *Position;
        int Count = Block->WritePosition - Block->ReadPosition;

        if ( Count > Left ) {
            Count = Left;
        }

        memcpy( Target + Done, Block->Data + Block->ReadPosition, Count );
        Left -= Count;
    }
    return Left == 0;
}

// clFifo::Save: writes the bytes to a file and leaves them in the queue.
bool clFifo::Save( const char* FileName )
{
    char Buffer[clMemoryElement::Capacity];
    FILE* File = fopen( FileName, "wb" );

    if ( File ) {
        for ( iterator Position = begin(); Position != end(); ++Position ) {
            clMemoryElement* Block = *Position;
            int Count = Block->WritePosition - Block->ReadPosition;

            if ( Count > clMemoryElement::Capacity ) {
                Count = clMemoryElement::Capacity;
            }
            memcpy( Buffer, Block->Data + Block->ReadPosition, Count );
            fwrite( Buffer, Count, 1, File );
        }
        fclose( File );
        return true;
    }
    return false;
}

// clFifo::Load: adds the bytes of a file.
bool clFifo::Load( const char* FileName )
{
    char Buffer[clMemoryElement::Capacity];
    FILE* File = fopen( FileName, "rb" );

    if ( File ) {
        while ( true ) {
            int Count = fread( Buffer, sizeof( Buffer ), 1, File );

            if ( Count != 0 ) {
                Write( Buffer, Count );
            } else {
                fclose( File );
                return true;
            }
        }
    }
    return false;
}
