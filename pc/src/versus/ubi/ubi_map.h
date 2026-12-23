// ubi_map.h -- the ubi.com library's map, as its lookups use it

#ifndef VERSUS_UBI_UBI_MAP_H
#define VERSUS_UBI_UBI_MAP_H

// guess: the map is STLport's red-black tree (colour, parent, left and right, then the key
// and the value), and its find is written after STLport's. Every name here is descriptive
// and invented.
struct UbiMapNodeBase {
    int Color;
    UbiMapNodeBase* Parent;
    UbiMapNodeBase* Left;
    UbiMapNodeBase* Right;
};

// UbiMapNextNode: the node with the next greater key, or the header after the last node.
inline UbiMapNodeBase* UbiMapNextNode( UbiMapNodeBase* Node )
{
    if ( Node->Right != 0 ) {
        Node = Node->Right;
        while ( Node->Left != 0 ) {
            Node = Node->Left;
        }
    } else {
        UbiMapNodeBase* Up = Node->Parent;

        while ( Node == Up->Right ) {
            Node = Up;
            Up = Up->Parent;
        }
        if ( Node->Right != Up ) {
            Node = Up;
        }
    }
    return Node;
}

template <class K, class V>
struct TUbiMapNode : public UbiMapNodeBase {
    K Key;
    V Value;
};

template <class K, class V>
struct TUbiMapIterator {
    TUbiMapIterator()
    {
    }

    TUbiMapIterator( UbiMapNodeBase* InNode )
        : Node( InNode )
    {
    }

    bool operator==( const TUbiMapIterator<K, V>& Other ) const
    {
        return Node == Other.Node;
    }

    bool operator!=( const TUbiMapIterator<K, V>& Other ) const
    {
        return Node != Other.Node;
    }

    TUbiMapIterator<K, V>& operator++()
    {
        Node = UbiMapNextNode( Node );
        return *this;
    }

    TUbiMapNode<K, V>* operator->() const
    {
        return (TUbiMapNode<K, V>*)Node;
    }

    UbiMapNodeBase* Node;
};

template <class K, class V>
class TUbiMap {
public:
    typedef TUbiMapIterator<K, V> Iterator;

    Iterator Begin()
    {
        return Iterator( Header->Left );
    }

    Iterator End()
    {
        return Iterator( Header );
    }

    Iterator Find( const K& Key )
    {
        return Iterator( FindNode( Key ) );
    }

    // The last node that is not less than the key, or the header when the key is absent.
    UbiMapNodeBase* FindNode( const K& Key ) const
    {
        UbiMapNodeBase* Last = Header;
        UbiMapNodeBase* Current = Header->Parent;

        while ( Current != 0 ) {
            if ( !( ( (TUbiMapNode<K, V>*)Current )->Key < Key ) ) {
                Last = Current;
                Current = Current->Left;
            } else {
                Current = Current->Right;
            }
        }
        if ( Last == Header || Key < ( (TUbiMapNode<K, V>*)Last )->Key ) {
            Last = Header;
        }
        return Last;
    }

    UbiMapNodeBase* Header;
    unsigned int Count;
};

#endif
