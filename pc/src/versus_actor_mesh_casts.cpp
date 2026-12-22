// versus_actor_mesh_casts.cpp -- the safe cast from an object to a skeletal mesh
#include "versus_build.h"
#include "versus_native_class_init.h"

// Object, if it is of class T or of a class made from it.
template<class T> T *Cast(UObject *Object)
{
    if (Object) {
        for (UField *Type = Object->GetClass(); Type; Type = Type->SuperField)
            if (Type == T::StaticClass())
                return (T *)Object;
    }
    return 0;
}

class USkeletalMesh : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_117c60(UObject **Objects)
{
    Escape(Cast<USkeletalMesh>(Objects[0]));
    Escape(Cast<USkeletalMesh>(Objects[1]));
}
