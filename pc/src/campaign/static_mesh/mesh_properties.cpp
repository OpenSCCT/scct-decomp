// mesh_properties.cpp -- finds the static meshes that the script variables of an object name
#include "../core/app_text.h"
#include "../core/compiled_out_check.h"
#include "../core/map_template.h"
#include "../mesh/static_mesh.h"
#include "../object/field_iterator.h"
#include "../object/property.h"

// Which property names which mesh
typedef TMap<UStaticMesh *, UProperty *> FMeshProperties;

// NameText: the name of an object. The name is invented.
inline const TCHAR *NameText(const UObject *Object) { return *Object->Name; }

// IsText: whether a string is a text. The name is invented.
inline UBOOL IsText(const FString &String, const TCHAR *Text) { return !appStricmp(*String, Text); }

// CollectPropertyMeshes: adds the static meshes that the properties of a structure name, without those for collision,
// and notes which property names which mesh. The name is invented.
void CollectPropertyMeshes(UStruct *Struct, BYTE *Data, TArray<UStaticMesh *> &Meshes, FMeshProperties *Properties)
{
    for (TFieldIterator<UProperty> It(Struct); It; ++It) {
        for (INT i = 0; i < It->ArrayDim; i++) {
            BYTE *Value = Data + i * It->ElementSize + It->Offset;
            check(Value);
            if (It->IsA(UObjectProperty::StaticClass())) {
                // FAKEMATCH: the original has a second condition here that this build compiles out
                UBOOL bCollision = 1 && IsText(FString(NameText(*It)), L"CollisionPrimitive");
                if (!bCollision) {
                    UStaticMesh *Mesh = Cast<UStaticMesh>(*(UObject **)Value);
                    if (Mesh) {
                        if (Mesh->unk_1d0) {
                            UStaticMesh *Streamed = Mesh;
                            Meshes.AddUniqueItem(Streamed);
                        }
                        if (Properties)
                            Properties->Set(Mesh, *It);
                    }
                }
            } else {
                check(Value);
                if (Cast<UStructProperty>(*It)) {
                    CollectPropertyMeshes(((UStructProperty *)*It)->Struct, Value, Meshes, Properties);
                } else if (Cast<UArrayProperty>(*It)) {
                    UArrayProperty *Array = Cast<UArrayProperty>(*It);
                    if (Array->Inner->IsA(UObjectProperty::StaticClass())) {
                        TArray<UObject *> &Objects = *(TArray<UObject *> *)Value;
                        for (INT j = 0; j < Objects.Num(); j++) {
                            UObject *Object = Objects(j);
                            UStaticMesh *Mesh = Cast<UStaticMesh>(Object);
                            if (Mesh) {
                                if (Mesh->unk_1d0) {
                                    UStaticMesh *Streamed = Mesh;
                                    Meshes.AddUniqueItem(Streamed);
                                }
                                if (Properties)
                                    Properties->Set(Mesh, *It);
                            }
                        }
                    }
                }
            }
        }
    }
}
