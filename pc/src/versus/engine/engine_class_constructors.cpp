// engine_class_constructors.cpp -- constructors that the engine registers for its classes
// InternalConstructor for an unidentified class (DECLARE_CLASS:
// Static void InternalConstructor(void* X) { new((EInternal*)X) TClass; }). The class's default
// constructor is inlined: it calls the base constructor at and installs the vtable.

typedef unsigned int size_t;

enum EInternal { EC_Internal };

inline void* operator new(size_t Size, EInternal* Mem) { return (void*)Mem; }
inline void operator delete(void* Object, EInternal* Mem) {}

// Base class whose constructor lives (unidentified).
class UPackageMap
{
public:
    __declspec(noinline) UPackageMap();
    virtual ~UPackageMap();
    int Fields[8];
};

// Derived class (unidentified).
class UPackageMapLevel : public UPackageMap
{
public:
    virtual ~UPackageMapLevel();
};

void ConstructPackageMapLevel(void* X)
{
    new((EInternal*)X) UPackageMapLevel;
}

// Scaffolding for the link, not part of the units.
int Touch(void*, int);
struct Member_Stand
{
    Member_Stand();
    ~Member_Stand();
    int Value;
};
UPackageMap::UPackageMap()
{
    Member_Stand A, B, C;
    for (int i = 0; i < 8; i++) Fields[i] = Touch(this, i);
}
void Driver_a8380(void* X) { ConstructPackageMapLevel(X); }
