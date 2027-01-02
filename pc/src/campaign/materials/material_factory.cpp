// material_factory.cpp -- the shader that stands for a texture with the marks of a surface
//
// VIEW: UMaterialFactory, to be joined with object/object.h
#include "../object/class.h"
#include "../object/object_flags.h"
#include "../core/containers.h"
#include "material.h"
#include "textures.h"

#define ANY_PACKAGE ((UObject *)-1)
#define RF_Standalone 0x00080000            // it stays although nothing refers to it

// The marks of a surface that older packages keep. The names are invented.
enum {
    SURFACE_Masked      = 0x00000002,
    SURFACE_Translucent = 0x00000004,
    SURFACE_Modulated   = 0x00000040,
    SURFACE_TwoSided    = 0x00000100,
    SURFACE_Alpha       = 0x00001000,
    SURFACE_Unlit       = 0x00400000
};

// The class is not proved: the function does not use its object.
class UMaterialFactory : public UObject {
public:
    UMaterial *MakeSurfaceShader(UMaterial *Material, DWORD SurfaceFlags);      // 0x6eae0
};

// UMaterialFactory::MakeSurfaceShader: finds or makes the shader that draws a material the way the marks of a surface
// say. The name is invented, the names of the shaders are the binary's.
UMaterial *UMaterialFactory::MakeSurfaceShader(UMaterial *Material, DWORD SurfaceFlags)
{
    UTexture *Texture = Cast<UTexture>(Material);
    if (Texture && Texture->EnvironmentMap) {
        FString BaseName = FString::Printf(L"%s_%sShiny", Texture->GetName(),
                                           SurfaceFlags & SURFACE_Alpha ? L"Const" : L"");
        FString Name = BaseName;
        if (SurfaceFlags & SURFACE_Alpha)
            Name += L"_Alpha";
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            FString CoordsName = FString::Printf(L"%s_EnvMapCoords", Texture->EnvironmentMap->GetName());
            UTexEnvMap *Coords = FindObject<UTexEnvMap>(ANY_PACKAGE, *CoordsName);
            if (!Coords) {
                Coords = ConstructObject<UTexEnvMap>(UTexEnvMap::StaticClass(), Texture->EnvironmentMap->GetOuter(),
                                                     FName(*CoordsName), RF_Public | RF_Standalone);
                switch (Texture->EnvMapTransformType) {
                case EMTT_ViewSpace:
                    Coords->EnvMapType = EM_CameraSpace;
                    break;
                case EMTT_WorldSpace:
                    Coords->EnvMapType = EM_WorldSpace;
                    break;
                }
                Coords->Material = Texture->EnvironmentMap;
            }
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*BaseName),
                                              RF_Public | RF_Standalone);
            Shader->Diffuse = Texture;
            Shader->Specular = Coords;
            if (SurfaceFlags & SURFACE_Alpha)
                Shader->Opacity = Texture;
            else
                Shader->SpecularityMask = Texture;
        }
        return Shader;
    } else if (SurfaceFlags & SURFACE_Unlit) {
        FString Name = FString::Printf(L"%s_Unlit%s", Material->GetName(),
                                       SurfaceFlags & SURFACE_TwoSided ? L"TwoSided" : L"");
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*Name),
                                              RF_Public | RF_Standalone);
            Shader->TwoSided = (SurfaceFlags & SURFACE_TwoSided) != 0;
            Shader->SelfIllumination = Material;
        }
        return Shader;
    } else if (SurfaceFlags & SURFACE_Alpha) {
        FString Name = FString::Printf(L"%s_Alpha%s", Material->GetName(),
                                       SurfaceFlags & SURFACE_TwoSided ? L"TwoSided" : L"");
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*Name),
                                              RF_Public | RF_Standalone);
            Shader->TwoSided = (SurfaceFlags & SURFACE_TwoSided) != 0;
            Shader->Diffuse = Material;
            Shader->Opacity = Material;
        }
        return Shader;
    } else if (SurfaceFlags & SURFACE_Masked) {
        FString Name = FString::Printf(L"%s_Masked%s", Material->GetName(),
                                       SurfaceFlags & SURFACE_TwoSided ? L"TwoSided" : L"");
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*Name),
                                              RF_Public | RF_Standalone);
            Shader->TwoSided = (SurfaceFlags & SURFACE_TwoSided) != 0;
            Shader->Diffuse = Material;
            Shader->Opacity = Material;
            Shader->OutputBlending = 1;
        }
        return Shader;
    } else if (SurfaceFlags & SURFACE_Modulated) {
        FString Name = FString::Printf(L"%s_Modulated%s", Material->GetName(),
                                       SurfaceFlags & SURFACE_TwoSided ? L"TwoSided" : L"");
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*Name),
                                              RF_Public | RF_Standalone);
            Shader->TwoSided = (SurfaceFlags & SURFACE_TwoSided) != 0;
            Shader->Diffuse = Material;
            Shader->OutputBlending = 2;
        }
        return Shader;
    } else if (SurfaceFlags & SURFACE_Translucent) {
        FString Name = FString::Printf(L"%s_Translucent%s", Material->GetName(),
                                       SurfaceFlags & SURFACE_TwoSided ? L"TwoSided" : L"");
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*Name),
                                              RF_Public | RF_Standalone);
            Shader->TwoSided = (SurfaceFlags & SURFACE_TwoSided) != 0;
            Shader->Diffuse = Material;
            Shader->OutputBlending = 3;
        }
        return Shader;
    } else if (SurfaceFlags & SURFACE_TwoSided) {
        FString Name = FString::Printf(L"%s_TwoTwoSided", Material->GetName());
        UShader *Shader = FindObject<UShader>(ANY_PACKAGE, *Name);
        if (!Shader) {
            Shader = ConstructObject<UShader>(UShader::StaticClass(), Material->GetOuter(), FName(*Name),
                                              RF_Public | RF_Standalone);
            Shader->TwoSided = (SurfaceFlags & SURFACE_TwoSided) != 0;
            Shader->Diffuse = Material;
        }
        return Shader;
    }
    return Material;
}
