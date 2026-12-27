// pixel_shader_1.h -- the shader compiler's back end for ps_1_1 to ps_1_4
//
// Every name of a class, a member or a method is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_PIXEL_SHADER_1_H
#define CAMPAIGN_LIB_D3DX_PIXEL_SHADER_1_H

#include "shader_target.h"

class CPixelShader1 : public CShaderTarget {
public:
    CPixelShader1();                                                                // 0x6cda59
    virtual ~CPixelShader1();                                                       // 0x6d53d8
    virtual int ParseSemantic(CCodeValue *value, int bDeclared);                    // 0x6d4716
    virtual int unk_c_method(int *unk4, int unk8);                                  // 0x6cda86
    virtual int SetLimits();                                                        // 0x6cdae5
    virtual int ReadsTooMuch(CCodeInstruction *instruction, unsigned int *operand); // 0x6d4c05
    virtual int WriteInstructions();                                                // 0x6d6196
    virtual int RewriteInstructions();                                               // 0x6d6215
    virtual int CheckRegisters();                                                   // 0x6d3fef
    virtual int ReadsLaterTemporary(CCodeInstruction *instruction, unsigned int index); // 0x6d4bb7
    virtual int WriteVersion();                                                     // 0x6d466a
    virtual int DeclareInput(CCodeValue *value, unsigned int *reg);                 // 0x6d4688
    virtual unsigned int GetOperation(unsigned int operation);                      // 0x6d464f
    virtual int FinishTokens();                                                     // 0x6d4667
    virtual int GetSwizzle(int *values, unsigned int count, unsigned int mask,
        unsigned int *swizzle);                                                     // 0x6d526f
    virtual int GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
        int *bAll);                                                                 // 0x6d4b5b
    // 0x6d46d4
    virtual int GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type);

    int WarnOfClampedInputs();                                                      // 0x6cdb9d
    int IsSwizzle(const int *components, const int *swizzle);                       // 0x6ce6d2
    int FindSwizzle(const int *swizzle, const int *components, unsigned int count);  // 0x6ce7ca
    int SetsPartOfColor(CCodeInstruction *instruction);                             // 0x6ce823
    int CheckTextures();                                                            // 0x6cf629
    unsigned int ReplaceRegister(CCodeInstruction **instructions, unsigned int first,
        unsigned int end, unsigned int value, CCodeValue *source, int *bFound);     // 0x6d10ab
    int FollowSources();                                                            // 0x6d1306
    // 0x6d1c08
    int unk_6d1c08(CCodeInstruction **instructions, unsigned int count, unsigned int reg);
    int unk_6d1fe8();                                                               // 0x6d1fe8
    int WriteDotFour();                                                             // 0x6d41df
    int WriteStage(unsigned int operation);                                         // 0x6d42b3
    int WriteLoad();                                                                // 0x6d43ef
    int WriteCoordinates();                                                         // 0x6d450b
    int WritePhase(CCodeInstruction **instructions, unsigned int count);            // 0x6d5e5f

    unsigned int TexcoordSizes[8];
    unsigned int ColorSizes[2];
    unsigned int FirstCount;
    unsigned int SecondCount;
    int unk_13c;
    CCodeInstruction **FirstPhase;  // ps_1_4 has two halves
    CCodeInstruction **SecondPhase;
    int unk_148[32];
    int unk_1c8[6];
    int unk_1e0[6];
    int SpecularVariable;
    unsigned int ZeroValue;
    unsigned int OneValue;
    int bReferenceReported;
};

#endif // CAMPAIGN_LIB_D3DX_PIXEL_SHADER_1_H
