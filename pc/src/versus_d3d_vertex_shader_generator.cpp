// versus_d3d_vertex_shader_generator.cpp -- writes and creates the vertex shader for a set of
// shader flags. Class and member names are invented unless a comment says otherwise.
typedef int INT;
typedef unsigned long DWORD;
typedef unsigned int UBOOL;

extern "C" __declspec(dllimport) int __cdecl sprintf(char *Buffer, const char *Format, ...);

#define D3DUSAGE_SOFTWAREPROCESSING 0x10

class UD3DRenderDevice {
public:
    // 0x5f7e0
    void CreateVertexShaderFromAsm(const char *Source, DWORD *Handle, DWORD Usage,
                                   const DWORD *Declaration);

    unsigned char unk_0[0x40dc];
    UBOOL UseHardwareVS;                // 0x40dc
};

struct UnnamedShaderGenerator {
    UD3DRenderDevice *RenDev;

    DWORD GenerateShader(DWORD Flags);
};

extern const DWORD *GShaderDeclaration;    // 0x10c4db78
extern char *GShaderCursor;                 // 0x10c4db88, the end of the text in GShaderSource
extern char GShaderLine[256];               // 0x10c859d8
extern char GShaderSource[];                // 0x10c85ad8

// Adds a string to the shader source.
#define APPEND_TEXT(Text)                   \
    {                                       \
        const char *Source = Text;          \
        while (*Source) {                   \
            *GShaderCursor++ = *Source++;   \
        }                                   \
    }

// Adds a line to the shader source.
#define APPEND_LINE(Text)   \
    APPEND_TEXT(Text)       \
    APPEND_TEXT("\n")

// Creates the shader whose source stands in GShaderSource and returns its handle.
inline DWORD CreateGeneratedShader(UD3DRenderDevice *RenDev)
{
    DWORD Handle = 0xffffffff;
    DWORD Usage;
    if (RenDev->UseHardwareVS) {
        Usage = 0;
    } else {
        Usage = D3DUSAGE_SOFTWAREPROCESSING;
    }
    RenDev->CreateVertexShaderFromAsm(GShaderSource, &Handle, Usage, GShaderDeclaration);
    return Handle;
}

// UnnamedShaderGenerator::GenerateShader, 0x6ae90
DWORD UnnamedShaderGenerator::GenerateShader(DWORD Flags)
{
    INT TexCoordIndex = 0;

    APPEND_LINE("vs.1.0")
    if (Flags & 8) {
        sprintf(GShaderLine, "mul r0.xyz, v0.xyz, c[%d].xyz", 28);
        APPEND_LINE(GShaderLine)
    } else {
        sprintf(GShaderLine, "mul r0.xyz, v0.xxx, c[%d].xyz", 28);
        APPEND_LINE(GShaderLine)
        sprintf(GShaderLine, "add r0.yz, r0.xyz, c[%d].xyz", 29);
        APPEND_LINE(GShaderLine)
        APPEND_LINE("mul r0.yz, r0.xyz, v0.xyz")
    }
    APPEND_LINE("sge r0.w, r0.x, r0.x")
    sprintf(GShaderLine, "m4x4 oPos, r0, c[ %d ]", 4);
    APPEND_LINE(GShaderLine)

    if (Flags & 4) {
        sprintf(GShaderLine, "m4x4 oT%d, r0, c[%d]", TexCoordIndex, 12);
        APPEND_LINE(GShaderLine)
        TexCoordIndex++;
    }
    if (Flags & 1) {
        sprintf(GShaderLine, "m4x4 r1, r0, c[%d]", 8);
        APPEND_LINE(GShaderLine)
        sprintf(GShaderLine, "mov oT%d, r1", TexCoordIndex);
        APPEND_LINE(GShaderLine)
        sprintf(GShaderLine, "sge oT%d.z, r0, r0", TexCoordIndex);
        APPEND_LINE(GShaderLine)
        TexCoordIndex++;
    }
    if (Flags & 2) {
        if ((Flags & 1) != 1) {
            sprintf(GShaderLine, "m4x4 r1, r0, c[%d]", 8);
            APPEND_LINE(GShaderLine)
        }
        sprintf(GShaderLine, "mov oT%d, r1", TexCoordIndex);
        APPEND_LINE(GShaderLine)
        sprintf(GShaderLine, "sge oT%d.z, r0, r0", TexCoordIndex);
        APPEND_LINE(GShaderLine)
        TexCoordIndex++;
    }
    if (Flags & 0x10) {
        sprintf(GShaderLine, "m4x4 oT%d, r0, c[%d]", TexCoordIndex, TexCoordIndex * 4 + 12);
        APPEND_LINE(GShaderLine)
    }

    sprintf(GShaderLine, "mov r1, c[%d]", 30);
    APPEND_LINE(GShaderLine)
    APPEND_LINE("mov r2, v0.x")
    sprintf(GShaderLine, "sub r2, c[%d], r2", 1);
    APPEND_LINE(GShaderLine)
    APPEND_LINE("mul r3, r2, r1")
    APPEND_LINE("mov oD0, r3")
    APPEND_LINE("mov oD1, r3")
    *GShaderCursor = 0;
    GShaderCursor = GShaderSource;

    return CreateGeneratedShader(RenDev);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_6ae90(UnnamedShaderGenerator *Generator, DWORD *Handles, DWORD Flags)
{
    Escape(&GShaderCursor);
    Escape(&GShaderDeclaration);
    Handles[Flags] = Generator->GenerateShader(Flags);
    Handles[Flags + 1] = Generator->GenerateShader(Flags + 1);
}
