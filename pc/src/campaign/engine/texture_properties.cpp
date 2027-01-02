// texture_properties.cpp -- finds the textures that the script variables of an object name
#include "../core/compiled_out_check.h"
#include "../core/map_template.h"
#include "../materials/material.h"
#include "../object/field_iterator.h"
#include "../object/property.h"
#include "texture_stream_views.h"

// CollectPropertyTextures: adds the textures of the materials that the properties of a structure name, and notes which
// property names which texture. The name is invented.
void CollectPropertyTextures(UStruct *Struct, BYTE *Data, TArray<UTexture *> &Textures, FTextureProperties *Properties)
{
    for (TFieldIterator<UProperty> It(Struct); It; ++It) {
        for (INT i = 0; i < It->ArrayDim; i++) {
            BYTE *Value = Data + i * It->ElementSize + It->Offset;
            check(Value);
            if (It->IsA(UObjectProperty::StaticClass())) {
                check(Value);
                UMaterial *Material = Cast<UMaterial>(*(UObject **)Value);
                if (Material) {
                    TArray<UTexture *> Found;
                    Material->CollectStreamedTextures(Found);
                    for (INT j = 0; j < Found.Num(); j++) {
                        Textures.AddUniqueItem(Found(j));
                        if (Properties)
                            Properties->Set(Found(j), *It);
                    }
                }
            } else {
                check(Value);
                if (Cast<UStructProperty>(*It)) {
                    CollectPropertyTextures(((UStructProperty *)*It)->Struct, Value, Textures, Properties);
                } else if (Cast<UArrayProperty>(*It)) {
                    UArrayProperty *Array = Cast<UArrayProperty>(*It);
                    if (Array->Inner->IsA(UObjectProperty::StaticClass())) {
                        TArray<UObject *> &Objects = *(TArray<UObject *> *)Value;
                        for (INT j = 0; j < Objects.Num(); j++) {
                            UObject *Object = Objects(j);
                            UMaterial *Material = Cast<UMaterial>(Object);
                            if (Material) {
                                TArray<UTexture *> Found;
                                Material->CollectStreamedTextures(Found);
                                for (INT k = 0; k < Found.Num(); k++) {
                                    Textures.AddUniqueItem(Found(k));
                                    if (Properties)
                                        Properties->Set(Found(k), *It);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
