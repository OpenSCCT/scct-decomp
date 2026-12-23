// online_friends.cpp -- functions at file offsets 0x20a9a0 to 0x20aaa0.

#include <list>
#include "../core/allocator_global.h"
#include "netz_globals.h"
#include "../lib/win32/kernel32.h"

// Thiscall method at VA 0x10b0a9a0 taking a 20-byte key. When the word at 0x15d8 is zero it returns
// false. Otherwise it erases the first entry of the list at 0x15cc whose bytes equal the key
// (compared through the function at VA 0x10ccace0; nodes freed through slot 2 of the allocator at
// VA 0x111c88a0), passes the word at 0x15d8, the buffer at 0x15dc and the key to the stdcall
// function at VA 0x10f27f60 and returns true. The class, method and member names are invented; the
// list is the compiler's library.

int Unk_10ccace0(const void* First, const void* Second, int Count);

void __stdcall Unk_10f27f60(int Value, void* Buffer, const void* Key);

template<class T> class UnkType_10b0a9a0_Allocator
{
public:
    typedef T value_type;
    typedef T* pointer;
    typedef const T* const_pointer;
    typedef T& reference;
    typedef const T& const_reference;
    typedef unsigned int size_type;
    typedef int difference_type;

    template<class Other> struct rebind
    {
        typedef UnkType_10b0a9a0_Allocator<Other> other;
    };

    // UnkType_10b0a9a0_Allocator::UnkType_10b0a9a0_Allocator
    UnkType_10b0a9a0_Allocator()
    {
    }

    // UnkType_10b0a9a0_Allocator::UnkType_10b0a9a0_Allocator
    template<class Other> UnkType_10b0a9a0_Allocator(const UnkType_10b0a9a0_Allocator<Other>&)
    {
    }

    pointer allocate(size_type Count);

    // UnkType_10b0a9a0_Allocator::deallocate
    void deallocate(pointer Block, size_type)
    {
        GUnk_111c88a0->Free(Block);
    }

    // UnkType_10b0a9a0_Allocator::construct
    void construct(pointer Block, const T& Value)
    {
        new((void*)Block) T(Value);
    }

    // UnkType_10b0a9a0_Allocator::destroy
    void destroy(pointer Block)
    {
        Block->~T();
    }

    // UnkType_10b0a9a0_Allocator::max_size
    size_type max_size() const
    {
        return 0x7fffffff / sizeof(T);
    }
};

struct UnkType_10b0a9a0_Key
{
    int unk_00;
    int unk_04;
    int unk_08;
    int unk_0c;
    int unk_10;
};

class UnkType_10b0a9a0
{
public:
    bool Unk_10b0a9a0(const UnkType_10b0a9a0_Key* Key);

private:
    typedef std::list<UnkType_10b0a9a0_Key, UnkType_10b0a9a0_Allocator<UnkType_10b0a9a0_Key> >
        KeyList;

    char unk_0000[0x15cc];
    KeyList unk_15cc;
    int unk_15d8;
    char unk_15dc[0x84];
};

// UnkType_10b0a9a0::Unk_10b0a9a0
bool UnkType_10b0a9a0::Unk_10b0a9a0(const UnkType_10b0a9a0_Key* Key)
{
    if ( !unk_15d8 )
    {
        return false;
    }
    for ( KeyList::iterator It = unk_15cc.begin(); It != unk_15cc.end(); ++It )
    {
        if ( Unk_10ccace0(Key, &*It, sizeof(UnkType_10b0a9a0_Key)) == 0 )
        {
            unk_15cc.erase(It);
            break;
        }
    }
    Unk_10f27f60(unk_15d8, unk_15dc, Key);
    return true;
}

// Thiscall method at VA 0x10b0aaa0 taking an identifier and two bytes. Inside the critical section
// at VA 0x112238a4 it finds the first entry of the list at 0x15cc whose word at 0x18 equals the
// identifier and stores the two bytes at 0x14 and 0x15. The class, method and member names are
// invented; the list is the compiler's library.

struct UnkType_10b0aaa0_Entry
{
    int unk_00[5];
    unsigned char unk_14;
    unsigned char unk_15;
    int unk_18;
};

class UnkType_10b0aaa0
{
public:
    void Unk_10b0aaa0(int Id, unsigned char First, unsigned char Second);

private:
    char unk_0000[0x15cc];
    std::list<UnkType_10b0aaa0_Entry> unk_15cc;
};

// UnkType_10b0aaa0::Unk_10b0aaa0
void UnkType_10b0aaa0::Unk_10b0aaa0(int Id, unsigned char First, unsigned char Second)
{
    std::list<UnkType_10b0aaa0_Entry>::iterator It;

    EnterCriticalSection(&GUnk_112238a4);
    for ( It = unk_15cc.begin(); It != unk_15cc.end(); ++It )
    {
        if ( Id == It->unk_18 )
        {
            It->unk_14 = First;
            It->unk_15 = Second;
            break;
        }
    }
    LeaveCriticalSection(&GUnk_112238a4);
}
