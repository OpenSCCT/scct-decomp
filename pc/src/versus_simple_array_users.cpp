// versus_simple_array_users.cpp -- an ordinary caller of the two-field array's destructor
//
// Compiled without /GL, as context. Retail calls FSimpleArray's destructor (0xca50) from ordinary
// objects too, which keeps the object in ecx where exception clean-up passes it.
class FSimpleArray {
public:
    ~FSimpleArray();
};

void DestroySimpleStorage(FSimpleArray *Array)
{
    Array->~FSimpleArray();
}
