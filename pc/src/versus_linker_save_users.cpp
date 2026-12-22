// versus_linker_save_users.cpp -- ordinary callers for the destructors a linker constructor unwinds
//
// Compiled without link-time code generation, as other retail objects that destroy linkers and
// their tables are, so the destructors keep their ordinary convention.
class FName;

class UObject {
public:
    virtual ~UObject();
};
class ULinker : public UObject {
public:
    virtual ~ULinker();
};
template<class T> class TArray {
public:
    ~TArray();
};

// Scaffolding for the link, not part of any unit.
void DestroyLinker(ULinker *Linker, TArray<int> *Integers, TArray<FName> *Names)
{
    Linker->ULinker::~ULinker();
    Integers->~TArray();
    Names->~TArray();
}
void (*GLinkerSaveDestroyLinker)(ULinker *, TArray<int> *, TArray<FName> *) = &DestroyLinker;
