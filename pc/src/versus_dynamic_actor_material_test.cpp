// versus_dynamic_actor_material_test.cpp -- whether an actor needs a sorted draw (Versus)
//
// FDynamicActor asks this of its actor. The test walks the materials that the actor draws with.
// Member names come from the retail script packages.
// The function names are ours, from what they return and from where the answers go.
typedef unsigned char BYTE;
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned long UBOOL;
typedef DWORD BITFIELD;

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }
};

class UClass;

class UObject {
public:
    BYTE unk_04[0x24 - 4];
    UClass *Class;              // 0x24

    virtual void unk_v00();
    virtual void unk_v04();
    virtual void unk_v08();
    virtual void unk_v0c();
    virtual void unk_v10();
    virtual void unk_v14();
    virtual void unk_v18();
    virtual void unk_v1c();
    virtual void unk_v20();
    virtual void unk_v24();
    virtual void unk_v28();
    virtual void unk_v2c();
    virtual void unk_v30();
    virtual void unk_v34();
    virtual void unk_v38();
    virtual void unk_v3c();
    virtual void unk_v40();
    virtual void unk_v44();
    virtual void unk_v48();
    virtual void unk_v4c();
    virtual void unk_v50();
    virtual void unk_v54();
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();

    UBOOL IsA(const UClass *SomeBase) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;         // 0x28
};

inline UBOOL UObject::IsA(const UClass *SomeBase) const
{
    for (UClass *Test = Class; Test; Test = Test->SuperField)
        if (Test == SomeBase)
            return 1;
    return 0;
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(&T::PrivateStaticClass) ? (T *)Src : 0;
}

class UMaterial : public UObject {
public:
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual UBOOL RequiresSorting();                    // 0x70
};

class UMesh : public UObject {
};

class ULodMesh : public UMesh {
public:
    BYTE unk_28[0x68 - 0x28];
    TArray<UMaterial *> Materials;                      // 0x68

    static UClass PrivateStaticClass;
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    BYTE unk_4[8];
};

class AActor;

class UStaticMesh : public UObject {
public:
    BYTE unk_28[0xdc - 0x28];
    TArray<FStaticMeshMaterial> Materials;              // 0xdc

    UMaterial *GetSkin(AActor *Owner, INT Index);
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;                         // 0x40
};

extern UEngine *GEngine;

enum EDrawType {
    DT_Sprite = 1,
    DT_Mesh = 2,
    DT_Brush = 3,
    DT_StaticMesh = 8,
    DT_Rain = 9,
    DT_Particle = 10,
    DT_AntiPortal = 11,
    DT_SoftBody = 13
};

class AActor : public UObject {
public:
    BYTE unk_28[0x100 - 0x28];
    UStaticMesh *StaticMesh;                            // 0x100
    BYTE unk_104[0x1bc - 0x104];
    UMesh *Mesh;                                        // 0x1bc
    BYTE unk_1c0[0x228 - 0x1c0];
    UMaterial *Texture;                                 // 0x228
    BYTE unk_22c[0x240 - 0x22c];
    TArray<UMaterial *> Skins;                          // 0x240
    BYTE unk_24c[0x2d9 - 0x24c];
    BYTE DrawType;                                      // 0x2d9
    BYTE unk_2da[0x2e8 - 0x2da];
    BITFIELD unk_2e8_b0 : 28;                           // 0x2e8
    BITFIELD bDisableSorting : 1;
    BITFIELD unk_2e8_b29 : 3;
    BYTE unk_2ec[0x2f8 - 0x2ec];

    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void unk_v78();
    virtual void unk_v7c();
    virtual void unk_v80();
    virtual void unk_v84();
    virtual void unk_v88();
    virtual void unk_v8c();
    virtual void unk_v90();
    virtual void unk_v94();
    virtual UMaterial *GetSkin(INT Index);              // 0x98
};

inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT Index)
{
    UMaterial *Skin = Owner->GetSkin(Index);
    if (Skin)
        return Skin;
    if (Materials(Index).Material)
        return Materials(Index).Material;
    return GEngine->DefaultMaterial;
}

struct FSBAttachment {
    AActor *AttachedActor;
    INT Hook;
    INT TargetX;
    INT TargetZ;
};

class AESoftBodyActor : public AActor {
public:
    UObject *SoftBody;                                  // 0x2f8
    TArray<FSBAttachment> Attach;                       // 0x2fc
};

// 0x1148d0: ActorRequiresSorting
UBOOL ActorRequiresSorting(AActor *Actor)
{
    if (Actor->bDisableSorting)
        return 0;

    if (Actor->DrawType == DT_StaticMesh && Actor->StaticMesh) {
        for (INT i = 0; i < Actor->StaticMesh->Materials.Num(); i++) {
            UMaterial *Material = Actor->StaticMesh->GetSkin(Actor, i);
            if (Material && Material->RequiresSorting())
                return 1;
        }
    } else if (Actor->DrawType == DT_Mesh && Cast<ULodMesh>(Actor->Mesh)) {
        ULodMesh *Mesh = (ULodMesh *)Actor->Mesh;
        for (INT i = 0; i < Mesh->Materials.Num(); i++) {
            UMaterial *Material = Mesh->Materials(i);
            if (Material && Material->RequiresSorting())
                return 1;
        }
    } else if (Actor->DrawType == DT_SoftBody && ((AESoftBodyActor *)Actor)->SoftBody) {
        AESoftBodyActor *SoftActor = (AESoftBodyActor *)Actor;
        if (SoftActor->Skins.Num()) {
            for (INT i = 0; i < SoftActor->Skins.Num(); i++) {
                if (SoftActor->Skins(i) && SoftActor->Skins(i)->RequiresSorting())
                    return 1;
            }
        } else if (SoftActor->Texture) {
            return SoftActor->Texture->RequiresSorting();
        } else {
            for (INT i = 0; i < SoftActor->Attach.Num(); i++) {
                if (ActorRequiresSorting(SoftActor->Attach(i).AttachedActor))
                    return 1;
            }
        }
    } else if (Actor->DrawType == DT_Rain) {
        return 1;
    } else if (Actor->DrawType == DT_Brush) {
        return 1;
    } else if (Actor->DrawType == DT_AntiPortal) {
        return 1;
    } else if (Actor->DrawType == DT_Particle) {
        return 1;
    } else if (Actor->DrawType == DT_Sprite) {
        return 1;
    }

    if (Actor->DrawType == DT_Mesh) {
        for (INT i = 0; i < Actor->Skins.Num(); i++) {
            if (Actor->Skins(i) && Actor->Skins(i)->RequiresSorting())
                return 1;
        }
    }
    return 0;
}
