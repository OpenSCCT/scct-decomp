// shader_target.h -- the shader compiler's back ends, which write a program as Direct3D tokens
//
// Every name of a class, a member or a method is invented: the library keeps none. What they say
// comes from what the methods do and from the messages they print.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_TARGET_H
#define CAMPAIGN_LIB_D3DX_SHADER_TARGET_H

#include "shader_comment.h"
#include "d3dx_error.h"
#include "shader_program.h"

// What a target says when a register number is too large for it.
#define E_INVALID_REGISTER 0x88760b59

// Flags of the compilation.
enum CompileFlag {
    COMPILE_DEBUG = 0x1,            // keep where every instruction comes from
    COMPILE_NO_OPTIMIZATION = 0x8
};

// The kinds of registers in a token of Direct3D 9.
enum RegisterType {
    REGISTER_TEMPORARY = 0,
    REGISTER_INPUT = 1,
    REGISTER_CONSTANT = 2,
    REGISTER_TEXTURE = 3,
    REGISTER_POSITION_OUTPUT = 4,
    REGISTER_COLOR_OUTPUT = 5,
    REGISTER_TEXCOORD_OUTPUT = 6,
    REGISTER_PIXEL_OUTPUT = 8,
    REGISTER_DEPTH_OUTPUT = 9,
    REGISTER_SAMPLER = 10
};

// The token of a register: its number, its type in two parts and the bit that every such token has.
#define RegisterToken(type, reg) \
    (0x80000000 | (((type) << 28) & 0x70000000) | (((type) << 8) & 0x1800) | ((reg) & 0x7ff))

// The high byte of a version token tells pixel shaders from vertex shaders.
enum ShaderVersion {
    VERSION_NUMBER = 0x0000ffff,
    VERSION_KIND = 0xffff0000,
    VERSION_TEXTURE = 0x54580100,   // "tx_1_0"
    VERSION_EFFECT = 0x46580200     // "fx_2_0"
};

// The four components of a register, as a source takes them.
struct ShaderSwizzle {
    int Component[4];
};

// Checks the tokens of a shader while they are written: an interface of the Direct3D 9 runtime.
class IShaderValidator {
public:
    virtual int __stdcall QueryInterface(const void *iid, void **object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
    virtual int __stdcall Begin(void *callback, void *context, unsigned int unk) = 0;
    virtual int __stdcall Instruction(const char *file, int line, const unsigned int *tokens,
        unsigned int count) = 0;
    virtual int __stdcall End() = 0;
};

// Where the tokens of one instruction stand and which values it sets.
struct InstructionRecord {
    const ShaderToken *Source;
    unsigned int Offset;
    unsigned int Outputs[4];
};

// One instruction of a small program that a target looks for. An operand below 0x10 is the result
// of the instruction with that index. The others are the values that the search gives back.
struct CodePattern {
    unsigned int Index;
    unsigned int Code;              // without the number of components
    unsigned int OperandCount;
    unsigned int Operands[3];
    unsigned int Modifiers;         // of the result where it is read
    int bCommutes;                  // the two operands may change places
};

// Which part of which variable a register holds.
struct RegisterPlace {
    int Variable;                   // zero where the register is free
    unsigned int Register;
};

int ComparePlacedVariables(unsigned int first, unsigned int second,
    const CCodeTables *tables);                                                     // 0x6e3860

// What all targets have in common.
class CShaderTarget : public CShaderCompiler {
public:
    CShaderTarget();                                                                // 0x6e3971
    virtual ~CShaderTarget();                                                       // 0x6e39ed
    virtual int ParseSemantic(CCodeValue *value, int bDeclared);                    // 0x6e44b0
    virtual int unk_c_method(int *unk4, int unk8);                                  // 0x6e9b88
    virtual int ReadsTooMuch(CCodeInstruction *instruction, unsigned int *operand); // 0x6e44be
    virtual int WriteInstructions();                                                  // 0x6e44c3
    virtual int RewriteInstructions();                                               // 0x6e44cc
    virtual int CheckRegisters();                                                   // 0x6e44b8
    virtual int ReadsLaterTemporary(CCodeInstruction *instruction,
        unsigned int index);                                                        // 0x6e44d2
    virtual int WriteVersion();                                                     // 0x6e44c9
    virtual int WriteConstant(unsigned int reg, const float *numbers);              // 0x6ea80d
    virtual int DeclareInput(CCodeValue *value, unsigned int *reg);                 // 0x6e44ab
    virtual int DeclareSampler(CCodeValue *value);                                  // 0x6e44a3
    virtual int CheckSamplers();                                                    // 0x6e44a8
    virtual unsigned int GetOperation(unsigned int operation);                      // 0x6e5d1f
    virtual int FinishTokens();                                                     // 0x6e5d17
    virtual int WriteOutput(unsigned int reg, unsigned int mask);                   // 0x6ea5b0
    // 0x6ea5c7
    virtual int WriteInput(unsigned int reg, unsigned int swizzle, unsigned int address);
    virtual int GetOutput(CCodeValue *value, unsigned int *reg, int *bAll);         // 0x6e60fb
    virtual int GetWriteMask(int *values, unsigned int count, unsigned int *mask,
        int bAll);                                                                  // 0x6e61ec
    virtual int GetInput(CCodeValue *value, unsigned int *reg, unsigned int *address); // 0x6e6390
    virtual int GetSwizzle(int *values, unsigned int count, unsigned int mask,
        unsigned int *swizzle);                                                     // 0x6e6597
    virtual int GetTemporaries(unsigned int instruction, int *values, unsigned int count,
        const unsigned int *excluded, unsigned int excludedCount);                  // 0x6e6688
    virtual int GetOutputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type,
        int *bColumn);                                                              // 0x6e61e4
    // 0x6e634c
    virtual int GetInputRegister(CCodeValue *value, unsigned int *reg, unsigned int *type);
    virtual int GetConstantCount();                                                 // 0x6e5d26
    virtual int AddRegisters(CShaderComment *comment, ShaderConstantInfo *constants,
        unsigned int first);                                                        // 0x6e5d2e
    // 0x6e5d29
    virtual int FindRegister(const CNodeVariable *variable, ShaderConstantInfo *constant);

    int MergeUses();                                                                // 0x6e4b93
    int IsTextureOperand(unsigned int index);                                       // 0x6e5358
    int SwapRegisters(unsigned int variable, unsigned int first, unsigned int second); // 0x6e56fd
    CCodeInstruction *FindUser(unsigned int code, CCodeInstruction *instruction,
        unsigned int *position, unsigned int operands, unsigned int uses);          // 0x6e578c
    int FindSources(unsigned int code, CCodeInstruction *instruction,
        CCodeInstruction **sources, unsigned int operands);                         // 0x6e59e5
    int ReserveTokens(unsigned int count);                                          // 0x6e6063
    int EndInstruction();                                                           // 0x6e6873
    int BeginTokens();                                                              // 0x6e6980
    int ReplaceInstructions(CCodeInstruction *instruction, CCodeInstruction **others,
        unsigned int count);                                                        // 0x6e4c0f
    int JoinAbsolute();                                                             // 0x6e4de1
    int JoinAbsoluteChoice();                                                       // 0x6e4ec3
    int ApplyModifier(int modifier, int allowed, int *inputs, int added,
        CCodeInstruction *user);                                                    // 0x6e765e
    int MatchOutputs(CCodeInstruction *instruction, int *values, unsigned int count,
        const unsigned int *order, unsigned int *places, unsigned int modifiers);   // 0x6e3a2d
    int MatchPattern(CCodeInstruction *instruction, const CodePattern *pattern,
        CCodeInstruction **instructions, unsigned int *count, int *values,
        const unsigned int *order, unsigned int components);                        // 0x6e3bd8
    int PlaceVariables(int target, unsigned int limit, unsigned int flags,
        unsigned int excluded, char letter);                                        // 0x6e3f78
    int JoinComparison();                                                           // 0x6e44d7
    int JoinMove();                                                                 // 0x6e48a3
    int FindComplementSource(int index, CCodeInstruction **instruction,
        int *operand);                                                              // 0x6e4f77
    int TryBlend(int *inverse, int *second, int *factor, int *first,
        CCodeInstruction *product, CCodeInstruction *sum, unsigned int position);   // 0x6e507d
    int JoinExpandedBlend();                                                        // 0x6e53c8
    int JoinRange();                                                                // 0x6e6bd8
    int JoinExpandedSum();                                                          // 0x6e7b39
    int MoveReads();                                                                // 0x6e69be
    int JoinBias();                                                                 // 0x6e7e90
    int JoinDoubling();                                                             // 0x6e816e
    int JoinSignedScale();                                                          // 0x6e84d6
    int JoinRoot();                                                                 // 0x6e8665
    int JoinProducts();                                                             // 0x6e87c3
    int JoinBlend();                                                                // 0x6e893d
    int JoinProductSum();                                                           // 0x6e8c69
    int unk_6e7b15();                                                               // 0x6e7b15
    int FindComplement(CCodeInstruction *instruction);                              // 0x6e82bf
    int JoinComplement();                                                           // 0x6e8441
    int AddPart(const int *components, unsigned int operands, unsigned int count);  // 0x6e5bb2
    int WriteToken(unsigned int token);                                             // 0x6e8e6d
    int BeginInstruction(unsigned int token);                                       // 0x6ea4a3
    int WriteOperand(unsigned int token);                                           // 0x6ea59e
    int Write(unsigned int operation, int *outputs, unsigned int outputCount, int *first,
        int *second, int *third, unsigned int inputCount, unsigned int firstModifier,
        unsigned int secondModifier, unsigned int thirdModifier);                   // 0x6ea62f
    int WriteTexture();                                                             // 0x6ea8d0
    int WriteProjectedTexture();                                                    // 0x6ea931
    int WriteBiasedTexture();                                                       // 0x6ea995
    int WriteDotAdd();                                                              // 0x6ea9f9
    int WriteClip();                                                                // 0x6eaa2e
    int WriteNegation();                                                            // 0x6eab5a
    int WriteBlend();                                                               // 0x6eac45
    int WriteNormalize();                                                           // 0x6ead57
    int WriteSum();                                                                 // 0x6eadf5
    int WriteMatrix();                                                              // 0x6eaf2a
    int WriteTernary(unsigned int operation);                                       // 0x6eb0db
    int WriteMove();                                                                // 0x6eb326
    int WriteScalar(unsigned int operation, int *outputs, int *inputs, unsigned int outputCount,
        unsigned int inputCount, unsigned int modifier, int unk1c);                 // 0x6eb14e
    int WriteReciprocal();                                                          // 0x6eb41a
    int WriteExponent();                                                            // 0x6eb440
    int WriteLogarithm();                                                           // 0x6eb45e
    int WriteRoot();                                                                // 0x6eb47c
    int WriteDot();                                                                 // 0x6eb52e
    int WriteReciprocalRoot();                                                      // 0x6eb5e8
    int WriteFraction();                                                            // 0x6eb438
    int WriteSmaller();                                                             // 0x6eb4f6
    int WriteLarger();                                                              // 0x6eb4fe
    int WriteIsLess();                                                              // 0x6eb506
    int WriteIsNotLess();                                                           // 0x6eb50e
    int WriteAddition();                                                            // 0x6eb516
    int WriteProduct();                                                             // 0x6eb51e
    int WriteDistance();                                                            // 0x6eb526
    int WriteLighting();                                                            // 0x6eb5d0
    int WriteChoice();                                                              // 0x6eb5d8
    int WriteAbsolute();                                                            // 0x6eb5e0
    int WriteNothing();                                                             // 0x6e5d14

    unsigned int InstructionIndex;
    CCodeInstruction *Instruction;
    const ShaderToken *Source;      // where the instruction comes from
    unsigned int *Tokens;
    unsigned int TokenCount;
    unsigned int TokenCapacity;
    unsigned int FirstToken;        // of the instruction that is being written
    unsigned int CheckedTokens;     // those that the validator has seen
    int unk_b4;
    InstructionRecord *Records;
    unsigned int RecordCount;
    unsigned int RecordCapacity;
    int unk_c4;
    int unk_c8;
    unsigned int AddressValue;
    int Temporaries[4];             // the values that GetTemporaries made last
    unsigned int TemporaryUse;      // the last instruction that used their register before
    unsigned int TemporaryRegister;
    int bRelativeAddresses;
    int bPreshader;
    int unk_f0;
    int unk_f4;
    int unk_f8[3];
    int LiteralRegisters;
    IShaderValidator *Validator;
};

#endif // CAMPAIGN_LIB_D3DX_SHADER_TARGET_H
