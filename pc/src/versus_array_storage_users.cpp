// versus_array_storage_users.cpp -- an ordinary caller of the array storage's destructor
//
// Compiled without /GL. Retail destroys arrays from ordinary code too, which leaves the object in
// ecx where unwind code passes it to ~FArray.
class FArray {
public:
    ~FArray();
};

void DestroyArrayStorage(FArray *Array) { Array->~FArray(); }
