// mesh_instance_cast.cpp -- the checked cast to USkeletalMeshInstance
#include "../build.h"
#include "../object/native_class_init.h"

template<class T> T *Cast(UObject *Object)
{
    if (Object) {
        for (UField *Type = Object->GetClass(); Type; Type = Type->SuperField)
            if (Type == T::StaticClass())
                return (T *)Object;
    }
    return 0;
}

class USkeletalMeshInstance : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Scaffolding for the link, not part of the unit.
USkeletalMeshInstance *Driver_Cast(UObject **Objects)
{
    USkeletalMeshInstance *First = Cast<USkeletalMeshInstance>(Objects[0]);
    return First ? First : Cast<USkeletalMeshInstance>(Objects[1]);
}
