// friend_lists.cpp -- what the page with the private messages does with its friends and messages as a whole
#include "string_cleanup.h"
#include "friend_messages_page.h"
#include "../core/app_text.h"
#include "../core/array_iterator.h"
#include "../core/sort.h"

// An array that clears a new element before it is set.
// VIEW: part of TArray, to be joined with core/containers.h
template<class T> class TZeroedArray : public TArray<T> {
public:
    INT AddItem(const T &Item)
    {
        INT Index = AddZeroed();
        (*this)(Index) = Item;
        return Index;
    }
};

// CompareFriends -- the order of two friends by name. The name is invented.
INT CompareFriends(const void *A, const void *B)
{
    const FFriendData *First = *(const FFriendData **)A;
    const FFriendData *Second = *(const FFriendData **)B;
    return appStricmp(*First->Name, *Second->Name);
}

// CFriendMessages::Clear -- forgets the friends and the messages. The name is invented.
void CFriendMessages::Clear()
{
    for (TArrayIterator<FFriendData *> It(Friends); It; ++It) {
        delete *It;
        *It = 0;
    }
    Friends.Reset();
    for (TArrayIterator<FMessageEntry *> Next(Messages); Next; ++Next) {
        delete *Next;
        *Next = 0;
    }
    Messages.Reset();
}

// CFriendMessages::Close -- lets go of the page and forgets everything. The name is invented.
bool CFriendMessages::Close()
{
    Manager = 0;
    Package = 0;
    Page = 0;
    Entry = 0;
    for (TArrayIterator<FFriendData *> It(Friends); It; ++It) {
        delete *It;
        *It = 0;
    }
    Friends.Reset();
    for (TArrayIterator<FMessageEntry *> Next(Messages); Next; ++Next) {
        delete *Next;
        *Next = 0;
    }
    Messages.Reset();
    bOpened = false;
    return true;
}

// CFriendMessages::SortFriends -- puts the friends into the order of their names. The name is invented.
void CFriendMessages::SortFriends()
{
    INT Count = Friends.Num();
    if (Count > 1) {
        FFriendData **Sorted = (FFriendData **)GMalloc->Malloc(Count * sizeof(FFriendData *), L"Menu");
        INT Last = 0;
        for (TArrayIterator<FFriendData *> It(Friends); It; ++It)
            Sorted[Last++] = *It;
        appQsort(Sorted, Count, sizeof(FFriendData *), CompareFriends);
        Friends.Reset();
        for (INT i = 0; i < Count; i++)
            Friends.AddItem(Sorted[i]);
        GMalloc->Free(Sorted);
    }
}

// Retail keeps both functions beside the code that puts them in line: the file adds an element as zeros first.
template INT TZeroedArray<FFriendData *>::AddItem(FFriendData *const &Item);
template INT TZeroedArray<FMessageEntry *>::AddItem(FMessageEntry *const &Item);
