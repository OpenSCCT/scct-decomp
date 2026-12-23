// versus_render_resource_serialize.cpp -- URenderResource::Serialize
#include "versus_script_object_types.h"
#include "versus_core_archive.h"

// Engine.RenderResource: 0x2c bytes
class URenderResource : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    INT unk_28;
};

// URenderResource::Serialize
void URenderResource::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << unk_28;
}
