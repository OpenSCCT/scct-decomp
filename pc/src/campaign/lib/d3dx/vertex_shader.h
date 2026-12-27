// vertex_shader.h -- the shader compiler's back end for vertex shaders and preshaders
//
// Every name of a class, a member or a method is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_VERTEX_SHADER_H
#define CAMPAIGN_LIB_D3DX_VERTEX_SHADER_H

#include "name_table.h"
#include "shader_target.h"

int __cdecl CompareEntries(const void *first, const void *second);                  // 0x687a77

class CVertexShader : public CShaderTarget {
public:
    CVertexShader(int bPreshader);                                                  // 0x6db7f6
    virtual ~CVertexShader();                                                       // 0x6db83c
    virtual int ParseSemantic(CCodeValue *value, int bDeclared);                    // 0x6da58d
    virtual int unk_c_method(int *unk4, int unk8);                                  // 0x6d981c
    virtual int SetLimits();                                                        // 0x6d9593
    virtual int ReadsTooMuch(CCodeInstruction *instruction, unsigned int *operand); // 0x6da351
    virtual int WriteInstructions();                                                // 0x6dc050
    virtual int RewriteInstructions();                                               // 0x6dbe5e
    virtual int CheckRegisters();                                                   // 0x6d9611
    virtual int ReadsLaterTemporary(CCodeInstruction *instruction, unsigned int index); // 0x6da50d
    virtual int WriteVersion();                                                     // 0x6da55b
    virtual int WriteConstant(unsigned int reg, const float *numbers);              // 0x6db481
    virtual int DeclareInput(CCodeValue *value, unsigned int *reg);                 // 0x6daa8f
    virtual int FinishTokens();                                                     // 0x6d983a
    // 0x6db3eb
    virtual int WriteInput(unsigned int reg, unsigned int swizzle, unsigned int address);
    virtual int GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
        int *bAll);                                                                 // 0x6d9730
    // 0x6d97e8
    virtual int GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type);
    virtual int GetConstantCount();                                                 // 0x6db462
    virtual int AddRegisters(CShaderComment *comment, ShaderConstantInfo *constants,
        unsigned int first);                                                        // 0x6db4f9
    // 0x6db6b1
    virtual int FindRegister(const CNodeVariable *variable, ShaderConstantInfo *constant);

    int unk_6d9869();                                                               // 0x6d9869
    int JoinDistance();                                                             // 0x6db863
    int WriteVertexFraction();                                                      // 0x6dadcf
    int WriteVertexExponent();                                                      // 0x6db08f
    int WriteVertexLogarithm();                                                     // 0x6db293
    int WriteAddress(unsigned int index);                                           // 0x6db2ef
    int WriteAddresses();                                                           // 0x6dbfdd

    CNameTable Registers;
    unsigned int RegisterCount;
    CNameTable Inputs;
    unsigned int InputCount;
    unsigned int ConstantCount;
};

#endif // CAMPAIGN_LIB_D3DX_VERTEX_SHADER_H
