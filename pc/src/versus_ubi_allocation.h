// versus_ubi_allocation.h -- how the classes of the ubi.com online library allocate

#ifndef VERSUS_UBI_ALLOCATION_H
#define VERSUS_UBI_ALLOCATION_H

// The library's allocation functions, recorded by address elsewhere. Their names are invented.
void* __stdcall UbiAllocate( unsigned int Size ) throw();
void __stdcall UbiRelease( void* Memory ) throw();

// The name of the class comes from the type information of its descendants.
namespace ExtAlloc {
    // OverrideAllocOperators: sends new and delete to the library's allocator.
    class OverrideAllocOperators {
    public:
        static void* __stdcall operator new( unsigned int Size )
        {
            return UbiAllocate( Size );
        }

        static void __stdcall operator delete( void* Memory )
        {
            UbiRelease( Memory );
        }

        // The forms the library's containers build their elements with.
        static void* __stdcall operator new( unsigned int, void* Where )
        {
            return Where;
        }

        static void __stdcall operator delete( void*, void* )
        {
        }

    protected:
        OverrideAllocOperators()
        {
        }

        OverrideAllocOperators( const OverrideAllocOperators& )
        {
        }

        ~OverrideAllocOperators()
        {
        }
    };
}

#endif
