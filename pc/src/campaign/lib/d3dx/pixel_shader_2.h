// pixel_shader_2.h -- the shader compiler's back end for ps_2_0
//
// Every name of a class, a member or a method is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_PIXEL_SHADER_2_H
#define CAMPAIGN_LIB_D3DX_PIXEL_SHADER_2_H

#include "shader_target.h"

// How a texture is read says what kind of texture it is.
enum TextureKind {
    TEXTURE_FLAT = 0x100000,
    TEXTURE_CUBE = 0x200000,
    TEXTURE_VOLUME = 0x400000,
    TEXTURE_KINDS = 0x700000
};

class CPixelShader2 : public CShaderTarget {
public:
    CPixelShader2();                                                                // 0x6d66c3
    virtual int ParseSemantic(CCodeValue *value, int bDeclared);                    // 0x6d7202
    virtual int unk_c_method(int *unk4, int unk8);                                  // 0x6d66e7
    virtual int SetLimits();                                                        // 0x6d6707
    virtual int ReadsTooMuch(CCodeInstruction *instruction, unsigned int *operand); // 0x6d75bd
    virtual int WriteInstructions();                                                // 0x6d8ba1
    virtual int RewriteInstructions();                                               // 0x6d92fc
    virtual int CheckRegisters();                                                   // 0x6d688c
    virtual int ReadsLaterTemporary(CCodeInstruction *instruction, unsigned int index); // 0x6d756f
    virtual int WriteVersion();                                                     // 0x6d6e6f
    virtual int DeclareInput(CCodeValue *value, unsigned int *reg);                 // 0x6d7017
    virtual int DeclareSampler(CCodeValue *value);                                  // 0x6d6e8d
    virtual int CheckSamplers();                                                    // 0x6d6f2b
    virtual int FinishTokens();                                                     // 0x6d6e4f
    virtual int GetWriteMask(int *values, unsigned int count, unsigned int *mask,
        int bAll);                                                                  // 0x6d675e
    virtual int GetSwizzle(int *values, unsigned int count, unsigned int mask,
        unsigned int *swizzle);                                                     // 0x6d8465
    virtual int GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
        int *bAll);                                                                 // 0x6d7519
    // 0x6d71b8
    virtual int GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type);

    int unk_6d7a3f();                                                               // 0x6d7a3f
    int unk_6d86c9();                                                               // 0x6d86c9
    int WriteLess();                                                                // 0x6d6a57
    int WriteNotLess();                                                             // 0x6d6b29
    int WriteMaximum();                                                             // 0x6d6bfb
    int WriteMinimum();                                                             // 0x6d6d25
    int IsSwizzle(const int *components, const int *swizzle);                       // 0x6d774d
    int FindSwizzle(const int *swizzle, const int *components);                     // 0x6d777a
    int MoveOutputs(CCodeInstruction **move, unsigned int count);                   // 0x6d7948
    int NeedsSwizzle(CCodeInstruction *instruction);                                // 0x6d85ff

    unsigned int TexcoordSizes[8];
    unsigned int ColorSizes[2];
    int ZeroValue;
    int OneValue;
    int bReferenceReported;
};

#endif // CAMPAIGN_LIB_D3DX_PIXEL_SHADER_2_H
