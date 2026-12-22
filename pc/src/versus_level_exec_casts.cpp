// versus_level_exec_casts.cpp -- the checked casts that the level's console commands use
//
// Each function is one instantiation of the engine's Cast template: it follows the super-class
// chain of the object's class and returns the object, or 0 when it is not of the asked type.
#include "versus_core_objects.h"

#define DECLARE_CAST_TARGET(Name)                                    \
    class Name : public UObject {                                    \
    public:                                                          \
        static UClass PrivateStaticClass;                            \
        static UClass *StaticClass() { return &PrivateStaticClass; } \
    };

DECLARE_CAST_TARGET(UProperty)
DECLARE_CAST_TARGET(UFunction)
DECLARE_CAST_TARGET(UnnamedProperty_10cc8958)

template UProperty *Cast<UProperty>(UObject *Src);
template UnnamedProperty_10cc8958 *Cast<UnnamedProperty_10cc8958>(UObject *Src);
template UFunction *Cast<UFunction>(UObject *Src);

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Casts(UObject **Objects)
{
#define USE_CAST(T)               \
    Escape(Cast<T>(Objects[0]));  \
    Escape(Cast<T>(Objects[1]));  \
    Escape(Cast<T>(Objects[2]));  \
    Escape(Cast<T>(Objects[3]));
    USE_CAST(UProperty)
    USE_CAST(UnnamedProperty_10cc8958)
    USE_CAST(UFunction)
}
