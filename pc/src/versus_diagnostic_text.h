// versus_diagnostic_text.h -- the strings the ubi.com online library builds its log lines in
//
// The template names come from the type information of the library's data classes.

#ifndef VERSUS_DIAGNOSTIC_TEXT_H
#define VERSUS_DIAGNOSTIC_TEXT_H

#include <string.h>

namespace ExtAlloc {
    template <class T>
    class Allocator;
}

namespace _STL {
    template <class T>
    struct char_traits;

    struct input_iterator_tag {
    };

    struct forward_iterator_tag : public input_iterator_tag {
    };

    struct bidirectional_iterator_tag : public forward_iterator_tag {
    };

    struct random_access_iterator_tag : public bidirectional_iterator_tag {
    };

    struct false_type {
    };

    template <class T>
    inline const T& max( const T& First, const T& Second )
    {
        return First < Second ? Second : First;
    }

    template <class T>
    inline random_access_iterator_tag iterator_category( const T* )
    {
        return random_access_iterator_tag();
    }

    // basic_string: a string kept as first, end and end of storage, always closed by a zero.
    template <class T, class Traits, class A>
    class basic_string {
    public:
        basic_string();
        ~basic_string();

        void reserve( size_t Count );

        basic_string& _M_append( const T* First, const T* Last, const forward_iterator_tag& );

        basic_string& _M_append_dispatch( const T* First, const T* Last, const false_type& )
        {
            return _M_append( First, Last, iterator_category( First ) );
        }

        basic_string& append( const T* First, const T* Last )
        {
            return _M_append_dispatch( First, Last, false_type() );
        }

        basic_string& append( const T* Text )
        {
            return append( Text, Text + Traits::length( Text ) );
        }

        // operator<<: adds a text and gives the string back for the next one.
        basic_string& operator<<( const T* Text )
        {
            append( Text );
            return *this;
        }

        // operator<<: adds one character.
        basic_string& operator<<( T Value )
        {
            push_back( Value );
            return *this;
        }

        size_t size() const
        {
            return Finish - Start;
        }

        const T* c_str() const
        {
            return Start;
        }

        // push_back: adds one character, doubling the storage when it is full.
        void push_back( T Value )
        {
            if ( Finish + 1 == EndOfStorage ) {
                reserve( size() + max( size(), (size_t)1 ) );
            }
            Traits::assign( Finish[1], T() );
            Traits::assign( *Finish, Value );
            ++Finish;
        }

    private:
        T* Start;
        T* Finish;
        T* EndOfStorage;
    };

    template <>
    struct char_traits<char> {
        static unsigned int length( const char* Text )
        {
            return strlen( Text );
        }

        static void assign( char& To, const char& From )
        {
            To = From;
        }
    };
}

typedef _STL::basic_string<char, _STL::char_traits<char>, ExtAlloc::Allocator<char> > clDataText;

#endif
