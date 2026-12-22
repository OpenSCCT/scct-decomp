// versus_vector_array_users.cpp -- an ordinary caller of the vector array's destructor
//
// Compiled without /GL. Retail destroys these arrays from ordinary code too, which leaves the
// object in ecx where unwind code passes it.
struct FVector;

class FArray {
public:
    ~FArray();
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
};

void DestroyVectorArray(TArray<FVector> *Array) { Array->~TArray(); }
