// material.h -- UMaterial and the materials that combine or change other materials
#ifndef CAMPAIGN_MATERIALS_MATERIAL_H
#define CAMPAIGN_MATERIALS_MATERIAL_H

#include "../core/archive.h"
#include "../object/class.h"
#include "../object/object_enums.h"

struct FMaterialPass;
struct FTexFlipParams;
class AActor;
class FFeedbackContext;
class FRenderInterface;
class UBitmapMaterial;
class UMaterial;
class UTexture;

// One material that another refers to. The names of the structure and of its members are invented.
struct FMaterialReference {
    UClass         *Class;          // the class that the reference allows
    UObject        *Object;
    INT             unk_08;
    TArray<BYTE>    unk_0c;         // the element type is open
};

// How UMaterial::ListTextures shows a texture. The names and the last parameters are invented.
typedef void (__cdecl *FBeginTextureFunc)(void *Context, INT X, INT Y, INT Last);
typedef void (__cdecl *FDrawTextureFunc)(void *Context, UMaterial *Texture, FString Label, INT X, INT &Y, INT Last);

// The names of the virtual functions are invented, except MaterialUSize and MaterialVSize, which scripts call.
// Engine.Material: 0x48 bytes
class UMaterial : public UObject {
public:
    // Slot 24: adds the materials it is made of
    virtual void GetReferences(TArray<FMaterialReference> &References) {}
    // Slot 25
    virtual INT MaterialUSize() { return 0; }
    // Slot 26
    virtual INT MaterialVSize() { return 0; }
    // Slot 27: the one bitmap that can stand for it, or 0
    virtual UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided,
        UBOOL &Masked, BYTE &AlphaRef, UBOOL &Blended) { return 0; }
    // Slot 28: adds the textures below it that are loaded in parts
    virtual void CollectStreamedTextures(TArray<UTexture *> &Textures) {}
    // Slot 29: adds itself and everything below it
    virtual void CollectMaterials(TArray<UMaterial *> &Materials) { Materials.AddUniqueItem(this); }
    // Slot 30: warns in the editor about textures that do not fit
    virtual void CheckTextures() {}
    // Slot 31
    virtual void SetupPass(FRenderInterface *RI, FMaterialPass *Pass) {}
    // Slot 32: whether there is one
    virtual bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass) { return false; }
    // Slot 33
    virtual void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass) {}
    // Slot 34
    virtual bool IsShaderMaterial() { return false; }
    // Slot 35
    virtual bool IsReflective() { return false; }
    // Slot 36
    virtual bool IsLit() { return false; }
    // Slot 37
    virtual bool IsTranslucent() { return false; }
    // Slot 38
    virtual bool WritesDepth() { return true; }
    // Slot 39: EBlendingMode
    virtual INT GetBlendingMode() { return 0; }
    // Slot 40
    virtual bool IsSelfLit() { return false; }
    // Slot 41: 0 to 1
    virtual FLOAT GetLightingTranslucency() { return 0.0f; }
    // Slot 42
    virtual bool CastsShadow() { return false; }
    // Slot 43
    virtual bool HasNormalMap() { return false; }
    // Slot 44
    virtual BYTE GetPunchThroughLevel(AActor *Owner) { return 0; }
    // Slot 45: the bitmap behind the shaders
    virtual UMaterial *GetBaseMaterial() { return 0; }
    // Slot 46: the color that the editor shows for its kind
    virtual bool GetDisplayColor(FColor &Color) { return false; }
    // Slot 47
    virtual bool GetDescription(FString &Text) { return false; }
    // Slot 48
    virtual bool GetFlipParams(FTexFlipParams &Params) { return false; }
    // Slot 49: shows each texture with its label
    virtual bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X,
                              INT Y, INT Indent) { return false; }
    // Slot 50
    virtual void SetShaderModel3() {}
    // Slot 51
    virtual void ClearShaderModel3() {}
    // Slot 52: names the slots that hold a CPU texture
    virtual void CheckCPUTextures(FFeedbackContext &Ar) {}

    UMaterial *FallbackMaterial;  // 0x28
    UTexture *EditorIcon;  // 0x2c
    UObject *EditorLayout;  // 0x30
    ESurfaceType SurfaceType;  // 0x34 written as a byte by the scripts, read as a whole
    DWORD bAcceptImpacts : 1;  // 0x38
    DWORD bLeaveFootStep : 1;
    DWORD bClimbable : 1;
    DWORD bIsFence : 1;  // invented name: the scripts do not declare this bit, APawn::CheckFence tests it
    BYTE BulletSurfType;  // 0x3c EBulletSurfaceType
    DWORD bRenderInEEV : 1;  // 0x40
    UMaterial *HeatMaterial;  // 0x44

    DECLARE_LAZY_CLASS(UMaterial)
};

enum EBlendingMode {
    Blending_Opaque,
    Blending_Alpha,
    Blending_Add,
    Blending_Modulated,
    Blending_Darken,
    Blending_Brighten,
    Blending_Invert,
    Blending_Multiply,
    Blending_Ghost,
    Blending_PlainColor,
    Blending_Burn,
    Blending_Dodge,
    Blending_Silhouette,
};

// Engine.RenderedMaterial: 0x48 bytes
class URenderedMaterial : public UMaterial {
public:
    DECLARE_LAZY_CLASS(URenderedMaterial)
};

enum EOutputBlending {
    OB_Normal,
    OB_Masked,
    OB_Modulate,
    OB_Translucent,
    OB_Invisible,
};

// Engine.Shader: 0x6c bytes
class UShader : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);

    UMaterial *Diffuse;  // 0x48
    UMaterial *Opacity;  // 0x4c
    UMaterial *Specular;  // 0x50
    UMaterial *SpecularityMask;  // 0x54
    UMaterial *SelfIllumination;  // 0x58
    UMaterial *SelfIlluminationMask;  // 0x5c
    UMaterial *Detail;  // 0x60
    BYTE OutputBlending;  // 0x64 EOutputBlending
    DWORD TwoSided : 1;  // 0x68
    DWORD Wireframe : 1;
    DWORD ModulateStaticLighting2X : 1;
    DWORD SpecialGlassShader : 1;

    DECLARE_LAZY_CLASS(UShader)
};

enum EColorOperation {
    CO_Use_Color_From_Material1,
    CO_Use_Color_From_Material2,
    CO_Multiply,
    CO_Add,
    CO_Subtract,
    CO_AlphaBlend_With_Mask,
    CO_Add_With_Mask_Modulation,
};

// Engine.Combiner: 0x5c bytes
class UCombiner : public UMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);

    BYTE CombineOperation;  // 0x48 EColorOperation
    UMaterial *Material1;  // 0x4c
    UMaterial *Material2;  // 0x50
    UMaterial *Mask;  // 0x54
    DWORD InvertMask : 1;  // 0x58
    DWORD Modulate2X : 1;
    DWORD UseVertexAlpha : 1;

    DECLARE_LAZY_CLASS(UCombiner)
};

enum EShaderType {
    ST_General,
    ST_ThinReflective,
    ST_Plastic,
    ST_Metal,
};

// Engine.PixelShaderMaterial: 0x60 bytes
class UPixelShaderMaterial : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);

    UMaterial *Base;  // 0x48
    UMaterial *Normal;  // 0x4c
    UMaterial *Mask;  // 0x50
    UMaterial *Specular;  // 0x54
    BYTE ShaderType;  // 0x58 EShaderType
    BYTE SpecularGlobalIntensity;  // 0x59
    BYTE DiffuseGlobalIntensity;  // 0x5a
    BYTE SpecularNFactor;  // 0x5b
    BYTE NormalMappingStrength;  // 0x5c
    BYTE FresnelMinReflection;  // 0x5d
    BYTE FresnelMaxReflection;  // 0x5e
    BYTE FresnelExponentialCurve;  // 0x5f

    DECLARE_LAZY_CLASS(UPixelShaderMaterial)
};

// Engine.Modifier: 0x4c bytes
class UModifier : public UMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);

    UMaterial *Material;  // 0x48

    DECLARE_LAZY_CLASS(UModifier)
};

// Engine.ColorModifier: 0x54 bytes
class UColorModifier : public UModifier {
public:
    FColor Color;  // 0x4c
    DWORD RenderTwoSided : 1;  // 0x50
    DWORD AlphaBlend : 1;

    DECLARE_LAZY_CLASS(UColorModifier)
};

// Engine.EGlow: 0x58 bytes
class UEGlow : public UModifier {
public:
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);

    UMaterial *GlowMaterial;  // 0x4c
    FColor GlowColorScale;  // 0x50
    DWORD bUnlit : 1;  // 0x54

    DECLARE_LAZY_CLASS(UEGlow)
};
UEGlow *FindGlow(UMaterial *Material);                      // 0x6e9d0

enum EPixelShaderType {
    EPST_ThermalScreenBlt,
};

// Engine.EPixelShader: 0x50 bytes
class UEPixelShader : public UModifier {
public:
    BYTE PixelShaderType;  // 0x4c EPixelShaderType

    DECLARE_LAZY_CLASS(UEPixelShader)
};

enum EZTest {
    ZT_None,
    ZT_LessEqual,
    ZT_Equal,
};

enum EFrameBufferBlending {
    FB_Overwrite,
    FB_Modulate,
    FB_AlphaBlend,
    FB_AlphaModulate_MightNotFogCorrectly,
    FB_Translucent,
    FB_Darken,
    FB_Brighten,
    FB_Invisible,
};

// Engine.FinalBlend: 0x60 bytes
class UFinalBlend : public UModifier {
public:
    void PostEditChange();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);

    BYTE FrameBufferBlending;  // 0x4c EFrameBufferBlending
    DWORD ZWrite : 1;  // 0x50
    BYTE ZTest;  // 0x54 EZTest
    DWORD AlphaTest : 1;  // 0x58
    DWORD TwoSided : 1;
    BYTE AlphaRef;  // 0x5c

    DECLARE_LAZY_CLASS(UFinalBlend)
};

enum ETexCoordCount {
    TCN_2DCoords,
    TCN_3DCoords,
    TCN_4DCoords,
};

enum ETexCoordSrc {
    TCS_Stream0,
    TCS_Stream1,
    TCS_Stream2,
    TCS_Stream3,
    TCS_Stream4,
    TCS_Stream5,
    TCS_Stream6,
    TCS_Stream7,
    TCS_WorldCoords,
    TCS_CameraCoords,
    TCS_WorldEnvMapCoords,
    TCS_CameraEnvMapCoords,
    TCS_ProjectorCoords,
    TCS_NoChange,
    TCS_NormalViewSpaceEnvMap,
};

// Engine.TexModifier: 0x54 bytes
class UTexModifier : public UModifier {
public:
    INT MaterialUSize();
    INT MaterialVSize();
    // 53: the transform of the texture coordinates, or 0
    virtual FMatrix *GetMatrix() { return 0; }
    // 54: whether the transform changes with time
    virtual UBOOL IsMoving() { return 0; }

    BYTE TexCoordSource;  // 0x4c ETexCoordSrc
    BYTE TexCoordCount;  // 0x4d ETexCoordCount
    DWORD TexCoordProjected : 1;  // 0x50

    DECLARE_LAZY_CLASS(UTexModifier)
};

enum ETexEnvMapType {
    EM_WorldSpace,
    EM_CameraSpace,
};

// Engine.TexEnvMap: 0x58 bytes
class UTexEnvMap : public UTexModifier {
public:
    FMatrix *GetMatrix();

    BYTE EnvMapType;  // 0x54 ETexEnvMapType

    DECLARE_LAZY_CLASS(UTexEnvMap)
};

// Engine.TexMatrix: 0x94 bytes
class UTexMatrix : public UTexModifier {
public:
    FMatrix *GetMatrix();

    FMatrix Matrix;  // 0x54

    DECLARE_LAZY_CLASS(UTexMatrix)
};

enum ETexOscillationType {
    OT_Pan,
    OT_Stretch,
};

// Engine.TexOscillator: 0xb0 bytes
class UTexOscillator : public UTexModifier {
public:
    FMatrix *GetMatrix();
    UBOOL IsMoving();

    FLOAT UOscillationRate;  // 0x54
    FLOAT VOscillationRate;  // 0x58
    FLOAT UOscillationPhase;  // 0x5c
    FLOAT VOscillationPhase;  // 0x60
    FLOAT UOscillationAmplitude;  // 0x64
    FLOAT VOscillationAmplitude;  // 0x68
    BYTE UOscillationType;  // 0x6c ETexOscillationType
    BYTE VOscillationType;  // 0x6d ETexOscillationType
    FMatrix M;  // 0x70

    DECLARE_LAZY_CLASS(UTexOscillator)
};

// Engine.TexPanner: 0xa4 bytes
class UTexPanner : public UTexModifier {
public:
    FMatrix *GetMatrix();
    UBOOL IsMoving();

    FRotator PanDirection;  // 0x54
    FLOAT PanRate;  // 0x60
    FMatrix M;  // 0x64

    DECLARE_LAZY_CLASS(UTexPanner)
};

// Engine.TexRotator: 0xa4 bytes
class UTexRotator : public UTexModifier {
public:
    FMatrix *GetMatrix();
    UBOOL IsMoving();

    FMatrix M;  // 0x54
    FRotator Rotation;  // 0x94
    DWORD ConstantRotation : 1;  // 0xa0

    DECLARE_LAZY_CLASS(UTexRotator)
};

// Engine.TexScaler: 0xa4 bytes
class UTexScaler : public UTexModifier {
public:
    FMatrix *GetMatrix();

    FMatrix M;  // 0x54
    FLOAT UScale;  // 0x94
    FLOAT VScale;  // 0x98
    FLOAT UOffset;  // 0x9c
    FLOAT VOffset;  // 0xa0

    DECLARE_LAZY_CLASS(UTexScaler)
};

// Engine.ConstantMaterial: 0x48 bytes
class UConstantMaterial : public URenderedMaterial {
public:
    // 53
    virtual FColor GetColor() { return FColor(0, 0, 0, 0); }

    DECLARE_LAZY_CLASS(UConstantMaterial)
};

// Engine.ConstantColor: 0x4c bytes
class UConstantColor : public UConstantMaterial {
public:
    FColor GetColor();

    FColor Color;  // 0x48

    DECLARE_LAZY_CLASS(UConstantColor)
};

enum EColorFadeType {
    FC_Linear,
    FC_Sinusoidal,
};

// Engine.FadeColor: 0x5c bytes
class UFadeColor : public UConstantMaterial {
public:
    FColor GetColor();

    FColor Color1;  // 0x48
    FColor Color2;  // 0x4c
    FLOAT FadePeriod;  // 0x50
    FLOAT FadePhase;  // 0x54
    BYTE ColorFadeType;  // 0x58 EColorFadeType

    DECLARE_LAZY_CLASS(UFadeColor)
};

// Engine.ERainMaterial: 0x50 bytes
class UERainMaterial : public URenderedMaterial {
public:
    UMaterial *rain;  // 0x48
    DWORD ModulateStaticLighting2X : 1;  // 0x4c

    DECLARE_LAZY_CLASS(UERainMaterial)
};

// Engine.ParticleMaterial.ParticleProjectorInfo: 0x4c bytes
struct FParticleProjectorInfo {
    UBitmapMaterial *BitmapMaterial;  // 0x0
    FMatrix Matrix;  // 0x4
    INT Projected;  // 0x44
    INT BlendMode;  // 0x48
};

// Engine.ParticleMaterial: 0x2e0 bytes
class UParticleMaterial : public URenderedMaterial {
public:
    INT ParticleBlending;  // 0x48
    INT BlendBetweenSubdivisions;  // 0x4c
    INT RenderTwoSided;  // 0x50
    INT UseTFactor;  // 0x54
    UBitmapMaterial *BitmapMaterial;  // 0x58
    INT AlphaTest;  // 0x5c
    INT AlphaRef;  // 0x60
    INT ZTest;  // 0x64
    INT ZWrite;  // 0x68
    INT Wireframe;  // 0x6c
    DWORD AcceptsProjectors : 1;  // 0x70
    INT NumProjectors;  // 0x74
    FParticleProjectorInfo Projectors[8];  // 0x78
    FColor GlowScale;  // 0x2d8
    DWORD IsGlowing : 1;  // 0x2dc

    DECLARE_LAZY_CLASS(UParticleMaterial)
};

#endif // CAMPAIGN_MATERIALS_MATERIAL_H
