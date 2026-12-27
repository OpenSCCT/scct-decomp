// class_default_constructor.cpp -- UClass's default constructor
#include "../build.h"
#include "../../unreal_types.h"
#include "field.h"
#include "../core/containers.h"
#include "uclass.h"

// A pointer and a count, both cleared by the constructor.
struct FTableHeader {       // name invented
    void *Data;
    INT   Count;

    FTableHeader() : Data(0), Count(0) {}
};

enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

// Scaffolding for the link, not part of the unit: the registration of the class UClass constructs
// through a function like this one (0x3ec10).
void Driver_ClassConstructor(void *X) { ::new((EInternal *)X) UClass; }
