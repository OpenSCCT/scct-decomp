// versus_ubi_lobby_names.h -- the names the ubi.com lobby client keeps to pick rooms by
//
// The class has no type information: its name and the names of its members are invented.

#ifndef VERSUS_UBI_LOBBY_NAMES_H
#define VERSUS_UBI_LOBBY_NAMES_H

#include "versus_ubi_text_stl.h"

namespace _STL {
    // _Identity: what a set takes its keys with.
    template <class T>
    struct _Identity {
        const T& operator()( const T& Value ) const
        {
            return Value;
        }
    };

    template <class K, class Compare, class A>
    class set {
    public:
        typedef _Rb_tree<K, K, _Identity<K>, Compare, A> _Rep_type;
        typedef typename _Rep_type::iterator iterator;

        _Rep_type _M_t;

        iterator end()
        {
            return _M_t.end();
        }

        size_t size() const
        {
            return _M_t._M_node_count;
        }

        pair<iterator, bool> insert( const K& Value )
        {
            return _M_t.insert_unique( Value );
        }

        void clear()
        {
            _M_t.clear();
        }

        iterator find( const K& Key )
        {
            return _M_t.find( Key );
        }
    };
}

namespace ExtAlloc {
    // set: the container with the library's own new and delete.
    template <class K, class Compare = _STL::less<K> >
    class set : public _STL::set<K, Compare, Allocator<K> >, public virtual OverrideAllocOperators {
    };
}

// clDataText: a string of the library's allocator.
typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

// The lobby client, as far as its names go.
class LobbyClient : public virtual ExtAlloc::OverrideAllocOperators {
public:
    // HasName: whether a name is one of those asked for, or none was.
    bool HasName( const char* Name );

    // SetNames: takes the names from a text, where they stand between separators.
    void SetNames( const char* Text );

private:
    unsigned char unk_04[0x20];
    ExtAlloc::set<clDataText> Names;
};

#endif
