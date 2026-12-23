// actor_casts.cpp -- checked casts from UObject to an actor, viewport or mesh type
//
// Each cast is one instantiation of the engine's Cast template: it follows the super-class chain
// of the object's class and returns the object, or 0 when it is not of the asked type.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "../math/engine_math.h"
#include "../object/objects.h"

#define DECLARE_CAST_TARGET(Name)                                  \
    class Name : public UObject {                                  \
    public:                                                        \
        static UClass PrivateStaticClass;                          \
        static UClass *StaticClass() { return &PrivateStaticClass; } \
    };

DECLARE_CAST_TARGET(UViewport)
DECLARE_CAST_TARGET(AESoftBodyActor)
DECLARE_CAST_TARGET(ULodMesh)
DECLARE_CAST_TARGET(AController)
DECLARE_CAST_TARGET(APawn)
DECLARE_CAST_TARGET(AEmitter)

template UViewport *Cast<UViewport>(UObject *Src);
template AESoftBodyActor *Cast<AESoftBodyActor>(UObject *Src);
template ULodMesh *Cast<ULodMesh>(UObject *Src);
template AController *Cast<AController>(UObject *Src);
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
    USE_CAST(UViewport)
    USE_CAST(AESoftBodyActor)
    USE_CAST(ULodMesh)
    USE_CAST(AController)
    USE_CAST(APawn)
    USE_CAST(AEmitter)
}
