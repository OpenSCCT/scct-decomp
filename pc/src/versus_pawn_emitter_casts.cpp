// versus_pawn_emitter_casts.cpp -- checked casts from UObject to a pawn and to an emitter
//
// Each cast is one instantiation of the engine's Cast template: it follows the super-class chain
// of the object's class and returns the object, or 0 when it is not of the asked type.
#include "versus_engine_math.h"
#include "versus_core_objects.h"

#define DECLARE_CAST_TARGET(Name)                                  \
    class Name : public UObject {                                  \
    public:                                                        \
        static UClass PrivateStaticClass;                          \
        static UClass *StaticClass() { return &PrivateStaticClass; } \
    };

DECLARE_CAST_TARGET(APawn)
DECLARE_CAST_TARGET(AEmitter)

template APawn *Cast<APawn>(UObject *Src);
template AEmitter *Cast<AEmitter>(UObject *Src);

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Casts(UObject **Objects)
{
#define USE_CAST(T)               \
    Escape(Cast<T>(Objects[0]));  \
    Escape(Cast<T>(Objects[1]));  \
    Escape(Cast<T>(Objects[2]));  \
    Escape(Cast<T>(Objects[3]));
    USE_CAST(APawn)
    USE_CAST(AEmitter)
}
