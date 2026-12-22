// versus_skeletal_mesh_raw_lists_users.cpp -- ordinary callers for the array destructors
//
// Compiled without link-time code generation, as other retail objects that destroy these arrays
// are, so both destructors keep their ordinary convention.
class FArray {
public:
    ~FArray();
};
template <class T> class TArray : public FArray {
public:
    ~TArray();
};

// Scaffolding for the link, not part of any unit.
void DestroyArrays(FArray *Array, TArray<int> *Integers)
{
    Array->~FArray();
    Integers->~TArray();
}
void (*GRawListsDestroyArrays)(FArray *, TArray<int> *) = &DestroyArrays;
