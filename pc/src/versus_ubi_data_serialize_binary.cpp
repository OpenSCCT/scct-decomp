// versus_ubi_data_serialize_binary.cpp -- how the ubi.com library reads a block of bytes back
#include "versus_ubi_data_list.h"
#include "versus_ubi_data_serialize.h"

extern "C" __declspec(dllimport) unsigned long __stdcall ntohl( unsigned long Value );

// MoveBytes: moves bytes and gives back the end of the copy.
inline void* MoveBytes( const void* First, const void* Last, void* Result ) throw()
{
    return Last == First
        ? Result
        : (char*)memmove( Result, First, (const char*)Last - (const char*)First )
            + ( (const char*)Last - (const char*)First );
}

inline void* MoveBytesBackward( const void* First, const void* Last, void* Result )
{
    const ptrdiff_t Size = (const char*)Last - (const char*)First;

    return Size > 0 ? memmove( (char*)Result - Size, First, Size ) : Result;
}

inline char* CopyPointers(
    const char* First, const char* Last, char* Result, const _STL::__true_type& )
{
    return (char*)MoveBytes( First, Last, Result );
}

inline char* CopyBackward(
    const char* First, const char* Last, char* Result, const _STL::__true_type& )
{
    return (char*)MoveBytesBackward( First, Last, Result );
}

struct BytesTag {
    static _STL::__true_type __cdecl Answer()
    {
        return _STL::__true_type();
    }
};

inline BytesTag BytesOf( char*, char* )
{
    return BytesTag();
}

inline char* TypeOf( const char* )
{
    return (char*)0;
}

template <class I, class O>
inline O CopyTagged( I First, I Last, O Result, const _STL::__true_type& )
{
    return CopyPointers(
        First, Last, Result, BytesOf( TypeOf( First ), TypeOf( Result ) ).Answer() );
}

inline _STL::__true_type IsPointer( const char* )
{
    return _STL::__true_type();
}

template <class I, class O>
inline O Copy( I First, I Last, O Result )
{
    return CopyTagged( First, Last, Result, IsPointer( First ) );
}

inline void DestroyRange( char*, char* )
{
}

typedef _STL::vector<char, ExtAlloc::Allocator<char> > ByteVector;

// FAKEMATCH: the original is _STL::vector<char>::_M_range_insert, which versus_stlport_vector.h has.
// Compiled from there it keeps an exception frame that the program does not have. This is the
// same function; it only takes the helpers above, which copy the way the header does and are
// known to throw nothing.
class ByteVectorInsert : public ByteVector {
public:
    void RangeInsert( char* Position, const char* First, const char* Last,
        const _STL::forward_iterator_tag& );
};

// ByteVectorInsert::RangeInsert: puts a range in front of Position.
void ByteVectorInsert::RangeInsert( char* Position, const char* First, const char* Last,
    const _STL::forward_iterator_tag& )
{
    if ( First != Last ) {
        size_t Count = Last - First;

        if ( (size_t)( _M_end_of_storage._M_data - _M_finish ) >= Count ) {
            const size_t After = _M_finish - Position;
            char* OldFinish = _M_finish;

            if ( After > Count ) {
                Copy( _M_finish - Count, _M_finish, _M_finish );
                _M_finish += Count;
                CopyBackward( Position, OldFinish - Count, OldFinish,
                    BytesOf( TypeOf( Position ), TypeOf( OldFinish ) ).Answer() );
                Copy( First, Last, Position );
            } else {
                const char* Middle = First + After;

                Copy( Middle, Last, _M_finish );
                _M_finish += Count - After;
                Copy( Position, OldFinish, _M_finish );
                _M_finish += After;
                Copy( First, Middle, Position );
            }
        } else {
            const size_t OldSize = size();
            const size_t Length = OldSize + _STL::max( OldSize, Count );
            char* NewStart = ( (ExtAlloc::Allocator<char>&)_M_end_of_storage ).allocate( Length );
            char* NewFinish = NewStart;

            try {
                NewFinish = Copy( _M_start, Position, NewStart );
                NewFinish = Copy( First, Last, NewFinish );
                NewFinish = (char*)MoveBytes( Position, _M_finish, NewFinish );
            } catch ( ... ) {
                DestroyRange( NewStart, NewFinish );
                _M_end_of_storage.deallocate( NewStart, Length );
                throw;
            }
            DestroyRange( _M_start, _M_finish );
            _M_clear();
            _M_start = NewStart;
            _M_finish = NewFinish;
            _M_end_of_storage._M_data = NewStart + Length;
        }
    }
}

// clDataSerialize::LoadBinary
bool clDataSerialize::LoadBinary( const clDataBin* Source, const char** Position,
    clDataList* Target )
{
    bool bFailed = false;
    const char* Current = *Position;
    const char* Last = Source->end();
    clDataBin* Value = new clDataBin;

    if ( Current != Last && Current + 1 != Last ) {
        char SizeBytes[4];

        SizeBytes[0] = *Current++;
        SizeBytes[1] = *Current++;
        SizeBytes[2] = *Current++;
        SizeBytes[3] = *Current++;

        unsigned long Size = ntohl( *(unsigned long*)SizeBytes );

        if ( (size_t)( Last - Current ) >= Size && Size <= (size_t)-1 ) {
            *Position = Current;
            Current += Size;
            Value->insert( Value->begin(), *Position, Current );
        } else {
            bFailed = true;
        }
    } else {
        bFailed = true;
    }
    Target->push_back( Value );
    *Position = Current;
    return bFailed ? false : true;
}
