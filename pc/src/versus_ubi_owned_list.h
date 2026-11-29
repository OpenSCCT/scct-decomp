// versus_ubi_owned_list.h -- the ubi.com library's list of owned objects

#ifndef VERSUS_UBI_OWNED_LIST_H
#define VERSUS_UBI_OWNED_LIST_H

// guess: the list is STLport's (a header node whose links point at itself when the list is
// empty, nodes of next, previous and value) and its members are written after STLport's.
// Every name here is descriptive and invented.
void __stdcall UbiReleaseNode( void* Node ) throw();

struct UbiListNodeBase {
    UbiListNodeBase* Next;
    UbiListNodeBase* Prev;
};

template <class T>
struct TUbiListNode : public UbiListNodeBase {
    T Data;
};

struct UbiListIteratorBase {
    UbiListIteratorBase()
    {
    }

    UbiListIteratorBase( UbiListNodeBase* InNode )
        : Node( InNode )
    {
    }

    void Increment()
    {
        Node = Node->Next;
    }

    void Decrement()
    {
        Node = Node->Prev;
    }

    bool operator==( const UbiListIteratorBase& Other ) const
    {
        return Node == Other.Node;
    }

    bool operator!=( const UbiListIteratorBase& Other ) const
    {
        return Node != Other.Node;
    }

    UbiListNodeBase* Node;
};

template <class T>
struct TUbiListIterator : public UbiListIteratorBase {
    TUbiListIterator()
    {
    }

    TUbiListIterator( UbiListNodeBase* InNode )
        : UbiListIteratorBase( InNode )
    {
    }

    TUbiListIterator( const TUbiListIterator<T>& Other )
        : UbiListIteratorBase( Other.Node )
    {
    }

    T& operator*() const
    {
        return ( (TUbiListNode<T>*)Node )->Data;
    }

    TUbiListIterator<T>& operator++()
    {
        Increment();
        return *this;
    }

    TUbiListIterator<T> operator++( int )
    {
        TUbiListIterator<T> Previous = *this;

        Increment();
        return Previous;
    }

    TUbiListIterator<T>& operator--()
    {
        Decrement();
        return *this;
    }
};

template <class T>
class TUbiList {
public:
    typedef TUbiListIterator<T> Iterator;

    ~TUbiList()
    {
        Clear();
        UbiReleaseNode( Header );
    }

    void Clear()
    {
        TUbiListNode<T>* Current = (TUbiListNode<T>*)Header->Next;

        while ( Current != Header ) {
            TUbiListNode<T>* Node = Current;

            Current = (TUbiListNode<T>*)Current->Next;
            UbiReleaseNode( Node );
        }
        Header->Next = Header;
        Header->Prev = Header;
    }

    Iterator Begin()
    {
        return Iterator( Header->Next );
    }

    Iterator End()
    {
        return Iterator( Header );
    }

    bool Empty() const
    {
        return Header->Next == Header;
    }

    T& Front()
    {
        return *Begin();
    }

    T& Back()
    {
        return *( --End() );
    }

    Iterator Erase( Iterator Position )
    {
        UbiListNodeBase* NextNode = Position.Node->Next;
        UbiListNodeBase* PrevNode = Position.Node->Prev;
        TUbiListNode<T>* Node = (TUbiListNode<T>*)Position.Node;

        PrevNode->Next = NextNode;
        NextNode->Prev = PrevNode;
        UbiReleaseNode( Node );
        return Iterator( NextNode );
    }

    Iterator Erase( Iterator First, Iterator Last )
    {
        while ( First != Last ) {
            Erase( First++ );
        }
        return Last;
    }

    // Allocates a node and copies a value into it; a function of its own in the image.
    TUbiListNode<T>* CreateNode( const T& Value );

    Iterator Insert( Iterator Position, const T& Value )
    {
        TUbiListNode<T>* Created = CreateNode( Value );
        UbiListNodeBase* NextNode = Position.Node;
        UbiListNodeBase* PrevNode = NextNode->Prev;

        Created->Next = NextNode;
        Created->Prev = PrevNode;
        PrevNode->Next = Created;
        NextNode->Prev = Created;
        return Iterator( Created );
    }

    void PopFront()
    {
        Erase( Begin() );
    }

    void PopBack()
    {
        Iterator Last = End();

        Erase( --Last );
    }

    UbiListNodeBase* Header;
};

// A list that owns the objects its elements point at.
template <class T>
class TUbiOwnedList : public TUbiList<T*> {
public:
    typedef TUbiListIterator<T*> Iterator;

    virtual ~TUbiOwnedList();
    virtual void RemoveAll();
    virtual void RemoveFirst();
    virtual void RemoveLast();
    virtual Iterator Erase( Iterator Position );
    virtual Iterator Erase( Iterator First, Iterator Last );
};

// TUbiOwnedList::~TUbiOwnedList: deletes every owned object; the base then frees the nodes.
template <class T>
TUbiOwnedList<T>::~TUbiOwnedList()
{
    RemoveAll();
}

// TUbiOwnedList::RemoveAll: deletes every owned object and unlinks every element.
template <class T>
void TUbiOwnedList<T>::RemoveAll()
{
    Erase( Begin(), End() );
}

// TUbiOwnedList::RemoveFirst: deletes the first element's object and unlinks the element.
template <class T>
void TUbiOwnedList<T>::RemoveFirst()
{
    if ( !Empty() ) {
        delete Front();
        PopFront();
    }
}

// TUbiOwnedList::RemoveLast: deletes the last element's object and unlinks the element.
template <class T>
void TUbiOwnedList<T>::RemoveLast()
{
    if ( !Empty() ) {
        delete Back();
        PopBack();
    }
}

// TUbiOwnedList::Erase: deletes one element's object and unlinks the element.
template <class T>
TUbiListIterator<T*> TUbiOwnedList<T>::Erase( Iterator Position )
{
    if ( Position != End() ) {
        delete *Position;
    }
    return TUbiList<T*>::Erase( Position );
}

// TUbiOwnedList::Erase: deletes the objects of a range of elements and unlinks the range.
template <class T>
TUbiListIterator<T*> TUbiOwnedList<T>::Erase( Iterator First, Iterator Last )
{
    for ( Iterator Position = First; Position != Last && Position != End(); ++Position ) {
        delete *Position;
    }
    return TUbiList<T*>::Erase( First, Last );
}

#endif
