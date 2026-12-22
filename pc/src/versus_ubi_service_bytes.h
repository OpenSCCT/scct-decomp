// versus_ubi_service_bytes.h -- the block of bytes a message of the ubi.com library can hold
//
// clDataBin and its base classes ExtAlloc::vector<char> and _STL::vector are in the type
// information of the program.

#ifndef VERSUS_UBI_SERVICE_BYTES_H
#define VERSUS_UBI_SERVICE_BYTES_H

#include "versus_ubi_service_data.h"

namespace _STL {
    template <class T, class A>
    class vector {
    public:
        vector();
        ~vector();

    protected:
        T* Start;
        T* Finish;
        T* EndOfStorage;
    };
}

namespace ExtAlloc {
    template <class T>
    class vector : public _STL::vector<T, Allocator<T> >, public virtual OverrideAllocOperators {
    public:
        vector()
        {
        }

        ~vector()
        {
        }
    };
}

// clDataBin: a block of bytes.
class clDataBin : public clData, public ExtAlloc::vector<char> {
public:
    clDataBin()
        : clData( Binary )
    {
    }

    virtual ~clDataBin()
    {
    }

    virtual void Format( clDataText& Output, unsigned Indent ) const;
    virtual void FormatAll( clDataText& Output, unsigned Indent ) const;
    virtual void AppendText( clDataText& Output ) const;
    virtual void Print() const;
    virtual unsigned ByteSize() const;
};

#endif
