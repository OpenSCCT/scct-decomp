// versus_actor_materials.cpp -- whether an actor's materials all allow drawing it unsorted
#include "versus_engine_math.h"
#include "versus_actor_members.h"

enum EDrawType {
    DT_Mesh = 2,
    DT_StaticMesh = 8,
    DT_SoftBody = 13
};

class UMaterial : public UObject {
public:
    virtual void CheckCircularReferences();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void MaterialUSize();
    virtual void MaterialVSize();
    virtual void VirtualSlot28();
    virtual void IsTransparent();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UBOOL VirtualSlot32();
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;
};
extern UEngine *GEngine;

struct FStaticMeshMaterial {
    UMaterial *Material;
    BYTE unk_4[8];
};

class UStaticMesh : public UObject {
public:
    BYTE unk_28[0xdc - 0x28];
    TArray<FStaticMeshMaterial> Materials;

    inline UMaterial *GetSkin(AActor *Owner, INT Index);
};

class ULodMesh : public UObject {
public:
    BYTE unk_28[0x68 - 0x28];
    TArray<UMaterial *> Materials;
};

struct FSoftBodyPart {
    AActor *Actor;
    BYTE unk_4[12];
};

class AESoftBodyActor : public AActor {
public:
    BYTE unk_2f8[4];
    TArray<FSoftBodyPart> Parts;
};

template<class T> T *Cast(UObject *Src);

// The element of an array whose storage unreal_containers.h leaves untyped.
template<class T> inline T &Item(const TArray<T> &Array, INT Index)
{
    return ((T *)Array.Data)[Index];
}

// The material a section is drawn with: the owner's skin, the mesh's own or the default one.
inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT Index)
{
    UMaterial *Skin = Owner->GetSkin(Index);
    if (!Skin) {
        Skin = Item(Materials, Index).Material;
        if (!Skin)
            Skin = GEngine->DefaultMaterial;
    }
    return Skin;
}

// AActor::HasUnsortedMaterials: slot 32 of a material answers for that one material. The name
// is invented; the test of bDisableSorting gives the role.
UBOOL AActor::HasUnsortedMaterials()
{
    if (bDisableSorting)
        return 1;
    switch (DrawType) {
    case DT_Mesh: {
        ULodMesh *LodMesh = Cast<ULodMesh>((UObject *)Mesh);
        if (LodMesh) {
            for (INT i = 0; i < LodMesh->Materials.ArrayNum; i++)
                if (Item(LodMesh->Materials, i) && !Item(LodMesh->Materials, i)->VirtualSlot32())
                    return 0;
        }
        for (INT i = 0; i < Skins.ArrayNum; i++)
            if (Item(Skins, i) && !Item(Skins, i)->VirtualSlot32())
                return 0;
        for (INT i = 0; i < Attached.ArrayNum; i++)
            if (Item(Attached, i) && !Item(Attached, i)->HasUnsortedMaterials())
                return 0;
        return 1;
    }
    case DT_StaticMesh: {
        if (!StaticMesh)
            return 0;
        for (INT i = 0; i < StaticMesh->Materials.ArrayNum; i++) {
            UMaterial *Material = StaticMesh->GetSkin(this, i);
            if (Material && !Material->VirtualSlot32())
                return 0;
        }
        return 1;
    }
    case DT_SoftBody: {
        AESoftBodyActor *Body = Cast<AESoftBodyActor>(this);
        if (!Body)
            return 0;
        if (Skins.ArrayNum) {
            for (INT i = 0; i < Skins.ArrayNum; i++)
                if (Item(Skins, i) && !Item(Skins, i)->VirtualSlot32())
                    return 0;
        } else {
            if (Texture)
                return Texture->VirtualSlot32();
            for (INT i = 0; i < Body->Parts.ArrayNum; i++)
                if (!Item(Body->Parts, i).Actor->HasUnsortedMaterials())
                    return 0;
        }
        return 1;
    }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_HasUnsortedMaterials(AActor **Actors, UBOOL *Out)
{
    Out[0] = Actors[0]->HasUnsortedMaterials();
    Out[1] = Actors[1]->HasUnsortedMaterials();
}
