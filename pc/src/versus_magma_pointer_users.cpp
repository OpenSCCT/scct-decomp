// versus_magma_pointer_users.cpp -- an ordinary caller of a counted pointer's destructor
//
// Compiled without /GL, as context. The Magma library itself releases counted pointers through
// this destructor (0x2a6d40), which keeps the pointer in ecx where the exception clean-up of
// FMagmaContext::Serialize passes it.
class FMagmaRefObject;

template<class T> class FMagmaSmartPtr {
public:
    ~FMagmaSmartPtr();
};

void ReleasePointer(FMagmaSmartPtr<FMagmaRefObject> *Pointer)
{
    Pointer->~FMagmaSmartPtr();
}
