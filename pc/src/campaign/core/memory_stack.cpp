// memory_stack.cpp -- FMemStack: how the memory stack gets and gives back its chunks
#include "app_strings.h"
#include "memory_allocator.h"
#include "output_device.h"

// VIEW: part of FMemStack, to be joined with mem_stack.h. The names of Initialize, FreeUnusedChunks, GetByteCount and
// Dump are invented.
class FMemStack {
public:
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT            DataSize;
        BYTE           Data[1];
    };

    BYTE          *Top;                     // the next free byte
    BYTE          *End;                     // the end of the top chunk
    INT            DefaultChunkSize;
    FTaggedMemory *TopChunk;

    static FTaggedMemory *UnusedChunks;     // 0x11316a08, chunks that no stack uses

    void Initialize(INT ChunkSize);                 // 0x401c60
    static void FreeUnusedChunks();                 // 0x401c90
    INT GetByteCount();                             // 0x401cc0
    void FreeChunks(FTaggedMemory *NewTopChunk);    // 0x401cf0
    static void DumpUnusedChunks();                 // 0x401da0
    void Dump(const TCHAR *Name);                   // 0x401dc0
    BYTE *AllocateNewChunk(INT MinSize);            // 0x401de0
};

// FMemStack::Initialize: an empty stack
void FMemStack::Initialize(INT ChunkSize)
{
    DefaultChunkSize = ChunkSize;
    TopChunk = 0;
    End = 0;
    Top = 0;
}

// FMemStack::FreeUnusedChunks: gives the chunks that no stack uses back to the allocator
void FMemStack::FreeUnusedChunks()
{
    while (UnusedChunks) {
        void *Old = UnusedChunks;
        UnusedChunks = UnusedChunks->Next;
        GMalloc->Free(Old);
    }
}

// FMemStack::GetByteCount: the bytes in use. Of the top chunk only those below Top count.
INT FMemStack::GetByteCount()
{
    INT Count = 0;
    for (FTaggedMemory *Chunk = TopChunk; Chunk; Chunk = Chunk->Next) {
        if (Chunk != TopChunk)
            Count += Chunk->DataSize;
        else
            Count += Top - Chunk->Data;
    }
    return Count;
}

// FMemStack::FreeChunks: lays the chunks above NewTopChunk aside
void FMemStack::FreeChunks(FTaggedMemory *NewTopChunk)
{
    while (TopChunk != NewTopChunk) {
        FTaggedMemory *RemoveChunk = TopChunk;
        TopChunk = TopChunk->Next;
        RemoveChunk->Next = UnusedChunks;
        UnusedChunks = RemoveChunk;
    }
    Top = 0;
    End = 0;
    if (TopChunk) {
        Top = TopChunk->Data;
        End = Top + TopChunk->DataSize;
    }
}

// Writes the size and the number of the chunks of a list to the log. The name is invented.
static void DumpChunks(const TCHAR *Name, FMemStack::FTaggedMemory *Chunk)
{
    DWORD Count = 0;
    DWORD Size = 0;
    for (; Chunk; Chunk = Chunk->Next) {
        Count++;
        Size += Chunk->DataSize + sizeof(FMemStack::FTaggedMemory);
    }
    GLog->Logf(L"- %s: %.2f KB, %u chunks", Name, Size / 1024.f, Count);
}

// FMemStack::DumpUnusedChunks
void FMemStack::DumpUnusedChunks()
{
    DumpChunks(L"(Unused)", UnusedChunks);
}

// FMemStack::Dump
void FMemStack::Dump(const TCHAR *Name)
{
    DumpChunks(Name, TopChunk);
}

// FMemStack::AllocateNewChunk: takes a chunk that is large enough from the unused ones, or a new one
BYTE *FMemStack::AllocateNewChunk(INT MinSize)
{
    FTaggedMemory *Chunk = 0;
    for (FTaggedMemory **Link = &UnusedChunks; *Link; Link = &(*Link)->Next) {
        if ((*Link)->DataSize >= MinSize) {
            Chunk = *Link;
            *Link = (*Link)->Next;
            break;
        }
    }
    if (!Chunk) {
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)GMalloc->Malloc(DataSize + sizeof(FTaggedMemory), L"MemChunk");
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}
