// versus_struct_link_users.cpp -- an ordinary caller for the map of versus_struct_link.cpp
//
// Compiled without /GL. FOwnedArray stands for FArray there. Retail calls FArray::~FArray
// (0x45d0) from ordinary objects too, which keeps the object in ecx where UStruct::Link's
// exception clean-up passes it.
class FArray {
};

class FOwnedArray : public FArray {
public:
    ~FOwnedArray();
};

void DestroyPairStorage(FOwnedArray *Storage)
{
    Storage->~FOwnedArray();
}
