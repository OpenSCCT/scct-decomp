// versus_array_destructors_link.cpp -- array destructors with their bodies, linked in as context
//
// Never a unit of its own. The body follows the recorded unit versus-array-actor-pointer-destructor
// (0x17bf30), which retail shares among all arrays of four-byte elements. With the body in the link
// the clean-up of a constructor passes the array on the stack, as retail does.
typedef int INT;

class UObject;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    ~FArray();
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
};

template<class T> TArray<T>::~TArray()
{
    Remove(0, ArrayNum, sizeof(T));
}

template class TArray<INT>;
template class TArray<UObject **>;

// Scaffolding for the link, not part of any unit.
void Driver_DestroyArrays(TArray<INT> *Integers, TArray<UObject **> *Pointers)
{
    Integers->~TArray();
    Pointers->~TArray();
}
void Driver_DestroyMoreArrays(TArray<INT> *Integers, TArray<UObject **> *Pointers)
{
    Pointers->~TArray();
    Integers->~TArray();
}
