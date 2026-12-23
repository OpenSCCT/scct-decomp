// object_unmerged.h -- UObject, the root of the engine's object classes
#ifndef VERSUS_OBJECT_OBJECT_UNMERGED_H
#define VERSUS_OBJECT_OBJECT_UNMERGED_H

#include "../../unreal_types.h"
#include "../core/name.h"
#include "object.h"

struct FGuid;
struct FFrame;
struct FStateFrame;
class UProperty;

// UObject::ObjectFlags bits. The names are open: no symbol evidence names these bits.

// UObject::StaticLoadObject flags
enum ELoadFlags {
    LOAD_NoWarn = 0x0002,
    LOAD_Quiet  = 0x2000
};

// A script native reads its parameters from the bytecode and writes its result.
#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

// A class of package Package whose class object is created on first use.
#define DECLARE_LAZY_CLASS_IN(Name, Package)                                        \
    static class UClass *PrivateStaticClass;                                        \
    static class UClass *GetPrivateStaticClass##Name(const TCHAR *InPackage);       \
    static void InitializePrivateStaticClass##Name();                               \
    static class UClass *StaticClass()                                              \
    {                                                                               \
        if (!PrivateStaticClass)                                                    \
        {                                                                           \
            PrivateStaticClass = GetPrivateStaticClass##Name(Package);              \
            InitializePrivateStaticClass##Name();                                   \
        }                                                                           \
        return PrivateStaticClass;                                                  \
    }

// A class of the Engine package whose class object is created on first use.
#define DECLARE_LAZY_CLASS(Name) DECLARE_LAZY_CLASS_IN(Name, L"Engine")

#endif // VERSUS_UNREAL_OBJECT_H
