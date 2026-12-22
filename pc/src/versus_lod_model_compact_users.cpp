// versus_lod_model_compact_users.cpp -- ordinary callers for the array destructors
//
// Compiled without link-time code generation, as other retail objects that destroy these arrays
// are, so the destructors keep their ordinary convention in the unwind code of 0x145ec0.
class FArray {
public:
    ~FArray();
};
template <class T> class TArray : public FArray {
public:
    ~TArray();
};
struct FVector;

// Scaffolding for the link, not part of any unit.
void DestroyLodArrays(FArray *Array, TArray<int> *Integers, TArray<FVector> *Vectors)
{
    Array->~FArray();
    Integers->~TArray();
    Vectors->~TArray();
}
void (*GLodDestroyArrays)(FArray *, TArray<int> *, TArray<FVector> *) = &DestroyLodArrays;
