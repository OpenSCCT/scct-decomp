// versus_wide_char_array_destructor_users.cpp -- ordinary callers for the character array destructor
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
void DestroyCharArrays(FArray *Array, TArray<unsigned short> *Characters)
{
    Array->~FArray();
    Characters->~TArray();
}
void (*GDestroyCharArrays)(FArray *, TArray<unsigned short> *) = &DestroyCharArrays;
