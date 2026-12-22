// versus_array_destructor_users.cpp -- an ordinary caller of the array destructor, as context
//
// Compiled without /GL. Retail calls FArray::~FArray (0x45d0) from ordinary objects too, which
// keeps the object in ecx where the exception clean-up of the /GL functions passes it.
class FArray {
public:
    ~FArray();
};

void DestroyStorage(FArray *Array)
{
    Array->~FArray();
}
