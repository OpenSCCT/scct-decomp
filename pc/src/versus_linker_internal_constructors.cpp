// versus_linker_internal_constructors.cpp -- constructing a class's default object in place
//
// Each class registers such a function; the engine calls it through a pointer with the memory it
// has allocated for the object.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Memory) { return Memory; }

// The constructors are units of versus_core_linker_constructors.cpp and
// versus_class_default_constructor.cpp.
class ULinker {
public:
    ULinker();
    static void InternalConstructor(void *Memory);
};

class ULinkerSave {
public:
    ULinkerSave();
    static void InternalConstructor(void *Memory);
};

class UClass {
public:
    UClass();
    static void InternalConstructor(void *Memory);
};

// ULinker::InternalConstructor
void ULinker::InternalConstructor(void *Memory)
{
    new((EInternal *)Memory) ULinker;
}

// ULinkerSave::InternalConstructor
void ULinkerSave::InternalConstructor(void *Memory)
{
    new((EInternal *)Memory) ULinkerSave;
}

// UClass::InternalConstructor
void UClass::InternalConstructor(void *Memory)
{
    new((EInternal *)Memory) UClass;
}

// Scaffolding for the link, not part of the units: the registrations keep the functions' addresses.
typedef void (*FConstructor)(void *);
void RegisterConstructor(FConstructor Constructor);
void Driver_RegisterConstructors()
{
    RegisterConstructor(&ULinker::InternalConstructor);
    RegisterConstructor(&ULinkerSave::InternalConstructor);
    RegisterConstructor(&UClass::InternalConstructor);
}
