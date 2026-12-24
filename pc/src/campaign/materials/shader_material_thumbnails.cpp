// shader_material_thumbnails.cpp -- the texture previews of the SCX materials in the editor's material browser
#include <string.h>

#include "shader_materials.h"

// Splits a list of names, as the preprocessor writes it, into its names. It writes the ends into the list
// itself. The names of the structure and of its functions are invented.
struct FNameList {
    ANSICHAR *Names[10];

    // Cuts the list. The name is invented.
    FNameList(ANSICHAR *List)
    {
        for (DWORD i = 0; i < ARRAY_COUNT(Names); i++) {
            while (*List && (*List < 33 || *List == ','))
                *List++ = 0;
            Names[i] = List;
            while (*List && *List > ' ' && *List != ',')
                List++;
        }
    }
    // One of the names. The operator is invented.
    ANSICHAR *operator[](INT i) { return Names[i]; }
};

// Copies a text of single bytes with its end into one of wide characters. The name is invented.
void CopyWide(const ANSICHAR *From, TCHAR *To)
{
    DWORD Length = strlen(From) + 1;
    for (DWORD i = 0; i < Length; i++)
        To[i] = From[i];
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_basic_material; the name is invented.
bool USCX_basic_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Normal, SpecularMask, HeightMap, HDRMask, Environment";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Normal, SpecularMask, HeightMap, HDRMask, Environment };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_canvas_material; the name is invented.
bool USCX_canvas_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_combine_material; the name is invented.
bool USCX_combine_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Materials[0]";
    static FNameList Names(List);
    UMaterial *Textures[] = { Materials[0] };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_depth_material; the name is invented.
bool USCX_depth_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "OriginalMaterial";
    static FNameList Names(List);
    UMaterial *Textures[] = { OriginalMaterial };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_decal_material; the name is invented.
bool USCX_decal_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "0";
    static FNameList Names(List);
    UMaterial *Textures[] = { 0 };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_eev_material; the name is invented.
bool USCX_eev_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "0";
    static FNameList Names(List);
    UMaterial *Textures[] = { 0 };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_glass_material; the name is invented.
bool USCX_glass_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Normal, HeightMap, Environment";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Normal, HeightMap, Environment };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_glow_material; the name is invented.
bool USCX_glow_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_gui_material; the name is invented.
bool USCX_gui_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_particle_material; the name is invented.
bool USCX_particle_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Normal";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Normal };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_skin_material; the name is invented.
bool USCX_skin_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "0";
    static FNameList Names(List);
    UMaterial *Textures[] = { 0 };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_rain_material; the name is invented.
bool USCX_rain_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_reflection_material; the name is invented.
bool USCX_reflection_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Dirt, CleanMask";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Dirt, CleanMask };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_state_material; the name is invented.
bool USCX_state_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Default";
    static FNameList Names(List);
    UMaterial *Textures[] = { Default };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_thermalvision_material; the name is invented.
bool USCX_thermalvision_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "0";
    static FNameList Names(List);
    UMaterial *Textures[] = { 0 };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_unlit_material; the name is invented.
bool USCX_unlit_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_volumetric_material; the name is invented.
bool USCX_volumetric_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "0";
    static FNameList Names(List);
    UMaterial *Textures[] = { 0 };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_water_material; the name is invented.
bool USCX_water_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Refraction, Environment";
    static FNameList Names(List);
    UMaterial *Textures[] = { Refraction, Environment };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_ALL_unlit_material; the name is invented.
bool USCX_ALL_unlit_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_BSP_basic_material; the name is invented.
bool USCX_BSP_basic_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Normal, SpecularMask";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_CHR_basic_material; the name is invented.
bool USCX_CHR_basic_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Normal, SpecularMask";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}

// Shows each of its textures under its name. Vtable slot 49 of USCX_STM_basic_material; the name is invented.
bool USCX_STM_basic_material::ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y, INT Indent)
{
    static ANSICHAR List[] = "Base, Normal, SpecularMask";
    static FNameList Names(List);
    UMaterial *Textures[] = { Base, Normal, SpecularMask };
    for (DWORD i = 0; i < ARRAY_COUNT(Textures); i++) {
        if (Textures[i] != GNoMaterial) {
            UBOOL Last = i == ARRAY_COUNT(Textures) - 1;
            Begin(Context, X, Y, Last);
            TCHAR Label[64];
            CopyWide(Names[i], Label);
            Draw(Context, Textures[i], Label, X + Indent, Y, Last);
        }
    }
    return true;
}
