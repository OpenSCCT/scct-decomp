// shader_program.h -- the D3DX 9 shader compiler's own code: variables, values and instructions
//
// Every name of a class, a member or a method is invented: the library keeps none. What they say
// comes from what the methods do with the tables.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_PROGRAM_H
#define CAMPAIGN_LIB_D3DX_SHADER_PROGRAM_H

#include "shader_nodes.h"

// An instruction's code holds the number of its components in the low 24 bits. The top four bits
// say how many operands belong to each component.
enum CodeMask {
    CODE_COUNT = 0x00ffffff,
    CODE_OPERATION = 0xff000000,
    CODE_FAMILY = 0xf0000000
};
enum CodeFamily {
    FAMILY_NONE = 0x00000000,
    FAMILY_UNARY = 0x10000000,
    FAMILY_BINARY = 0x20000000,
    FAMILY_SPECIAL = 0x30000000,
    FAMILY_TEXTURE = 0x40000000,
    FAMILY_TERNARY = 0x50000000
};
enum CodeOperation {
    CODE_NOTHING = 0x00000000,
    CODE_MOVE = 0x10000000,
    CODE_UNARY_11 = 0x11000000,
    CODE_UNARY_12 = 0x12000000,
    CODE_UNARY_13 = 0x13000000,
    CODE_UNARY_14 = 0x14000000,
    CODE_UNARY_15 = 0x15000000,
    CODE_UNARY_16 = 0x16000000,
    CODE_BINARY_20 = 0x20000000,
    CODE_BINARY_21 = 0x21000000,
    CODE_BINARY_24 = 0x24000000,
    CODE_BINARY_25 = 0x25000000,
    CODE_DOT = 0x30000000,
    CODE_INPUT = 0x31000000,
    CODE_OUTPUT = 0x32000000,
    CODE_SPECIAL_33 = 0x33000000,
    CODE_SPECIAL_34 = 0x34000000,
    CODE_SPECIAL_35 = 0x35000000,
    CODE_TEXTURE_40 = 0x40000000,
    CODE_TEXTURE_41 = 0x41000000,
    CODE_TEXTURE_42 = 0x42000000,
    CODE_TEXTURE_43 = 0x43000000,
    CODE_TEXTURE_44 = 0x44000000,
    CODE_TEXTURE_45 = 0x45000000,
    CODE_TEXTURE_46 = 0x46000000,
    CODE_TEXTURE_47 = 0x47000000,
    CODE_TEXTURE_48 = 0x48000000,
    CODE_TEXTURE_49 = 0x49000000,
    CODE_TEXTURE_4A = 0x4a000000,
    CODE_TEXTURE_4B = 0x4b000000,
    CODE_TEXTURE_4C = 0x4c000000,
    CODE_TEXTURE_4D = 0x4d000000,
    CODE_TEXTURE_4E = 0x4e000000,
    CODE_TEXTURE_4F = 0x4f000000,
    CODE_TERNARY_50 = 0x50000000
};

// What is known of a constant's number.
enum ValueFlags {
    VALUE_ZERO_OR_ONE = 0x01,
    VALUE_WHOLE = 0x02,
    VALUE_NOT_NEGATIVE = 0x04,
    VALUE_NOT_POSITIVE = 0x08,
    VALUE_UP_TO_ONE = 0x10,
    VALUE_LITERAL = 0x20
};

enum VariableFlags {
    VARIABLE_LITERAL = 0x80
};

// A variable of the program: up to four components with a register.
class CCodeVariable {
public:
    CCodeVariable();                                                                // 0x6eb61e
    ~CCodeVariable();                                                               // 0x6eb621
    int Initialize(int id, unsigned int flags, int unk8, unsigned int columns);     // 0x6eb622
    int Initialize(const CCodeVariable *source);                                    // 0x6eb668

    int unk_0;
    unsigned int Flags;
    int unk_8;
    unsigned int Columns;
    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    int unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
};

// One number that the program computes, reads or knows.
class CCodeValue {
public:
    CCodeValue();                                                                   // 0x6b5f6b
    ~CCodeValue();
    int Initialize(unsigned int variable, unsigned int unk8, unsigned int unkc,
        double number);                                                             // 0x6b5f6f
    int Initialize(const CCodeValue *source);                                       // 0x6b5fca
    int CopyUse(const CCodeValue *source);                                          // 0x6b6063

    unsigned int Variable;
    unsigned int unk_4;
    unsigned int unk_8;
    unsigned int unk_c;
    double Number;
    unsigned int Flags;
    int unk_1c;
    int Modifiers;
    int Source;
    int unk_28;
    int Instruction;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    CNode *Node;
    int unk_48;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
};

// One instruction: numbers of values that it reads and of values that it sets.
class CCodeInstruction {
public:
    CCodeInstruction();                                                             // 0x6b5a49
    ~CCodeInstruction();                                                            // 0x6b5a78
    int Initialize(unsigned int code, unsigned int inputCount, unsigned int outputCount,
        int bAnyCount);                                                             // 0x6b5aa0
    int Initialize(const CCodeInstruction *source);                                 // 0x6b5cdb
    int CopyUse(const CCodeInstruction *source);                                    // 0x6b5d82
    unsigned int GetInputs(unsigned int operand, int **inputs);                     // 0x6b5d9c
    int IsNothing();                                                                // 0x6b5dd6
    int IsMove();                                                                   // 0x6b5de3
    int IsUnary11();                                                                // 0x6b5df5
    int IsDot();                                                                    // 0x6b5e07
    int IsInput();                                                                  // 0x6b5e19
    int IsOutput();                                                                 // 0x6b5e2b
    int IsSpecial34();                                                              // 0x6b5e3d
    int IsUnary();                                                                  // 0x6b5e4f
    int IsBinary();                                                                 // 0x6b5e61
    int IsTernary();                                                                // 0x6b5e73
    int IsTexture();                                                                // 0x6b5e85
    int IsSpecial();                                                                // 0x6b5e97
    int IsCommutative();                                                            // 0x6b5ea7
    unsigned int GetOutputs(unsigned int operand, int **outputs);                   // 0x6b5efb

    unsigned int Code;
    unsigned int InputCount;
    int *Inputs;
    unsigned int OutputCount;
    int *Outputs;
    int unk_14;
    int *unk_18;
    int unk_1c;
    int *unk_20;
    int unk_24;
    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
};

// The three tables of a program.
class CCodeTables {
public:
    CCodeTables();                                                                  // 0x6b5411
    virtual ~CCodeTables();                                                         // 0x6b5998
    int AddVariable(CCodeVariable *variable);                                       // 0x6b5497
    int AddValue(CCodeValue *value);                                                // 0x6b554f
    int AddInstruction(CCodeInstruction *instruction);                              // 0x6b56b5
    int AddVariable(int unk0, unsigned int flags, int unk8, unsigned int columns);  // 0x6b576d
    int AddValue(unsigned int variable, unsigned int unk8, unsigned int unkc,
        double number);                                                             // 0x6b57c4
    int AddInstruction(unsigned int code, unsigned int inputCount,
        unsigned int outputCount);                                                  // 0x6b5820
    int CopyVariable(const CCodeVariable *source);                                  // 0x6b5875
    int CopyValue(const CCodeValue *source);                                        // 0x6b58c0
    int CopyInstruction(const CCodeInstruction *source);                            // 0x6b590b
    CCodeVariable *GetVariable(unsigned int index);                                 // 0x6b5956
    CCodeValue *GetValue(unsigned int index);                                       // 0x6b596c
    CCodeInstruction *GetInstruction(unsigned int index);                           // 0x6b5982

    unsigned int VariableCount;
    unsigned int ValueCount;
    unsigned int InstructionCount;
    CCodeVariable **Variables;
    CCodeValue **Values;
    CCodeInstruction **Instructions;
    unsigned int VariableCapacity;
    unsigned int ValueCapacity;
    unsigned int InstructionCapacity;
};

typedef int (*CodeComparison)(unsigned int first, unsigned int second, const CCodeTables *tables);
int CompareNumbers(unsigned int first, unsigned int second, const CCodeTables *tables);
int ComparePlaces(unsigned int first, unsigned int second, const CCodeTables *tables);
int CompareIndices(unsigned int first, unsigned int second, const CCodeTables *tables);
int CompareInstructions(unsigned int first, unsigned int second, const CCodeTables *tables);
void HeapSort(CodeComparison compare, unsigned int *indices, unsigned int count,
    const CCodeTables *tables);                                                     // 0x6b6187

// Kind 0x11: a value of the program as an expression, as deep as the matcher wants it.
class CNodeCode : public CNode {
public:
    CNodeCode();                                                                    // 0x6b5140
    CNodeCode(const ShaderToken *token, int unk30, int unk34, int unk38);           // 0x6b517c
    virtual ~CNodeCode();                                                           // 0x6b51cc
    virtual CNode *Copy();                                                          // 0x6b5213

    ShaderToken Token;
    int unk_30;
    int unk_34;
    int unk_38;
    CNode *unk_3c;
    CNode *unk_40;
    CNode *unk_44[4];
    int unk_54;
    int unk_58;
};

// Kind 0x12: a register of the target.
class CNodeRegister : public CNode {
public:
    CNodeRegister();                                                                // 0x6b52d8
    CNodeRegister(int unk10, int unk14, int unk18, int unk1c, CNode *unk28);        // 0x6b530b
    virtual ~CNodeRegister();                                                       // 0x6b5351
    virtual CNode *Copy();                                                          // 0x6b536f

    int unk_10;
    int unk_14;
    int unk_18;
    int unk_1c;
    unsigned int WriteMask;
    unsigned int Swizzle;
    CNode *unk_28;
};

// Turns the nodes of a program into code and makes the code smaller.
class CShaderCompiler : public CCodeTables {
public:
    CShaderCompiler();                                                              // 0x6b629c
    virtual ~CShaderCompiler();                                                     // 0x6b62dd
    virtual int unk_4_method();                                                     // 0x6ba237
    virtual int unk_8_method();                                                     // 0x6b62f7
    virtual int unk_c_method(int unk4, int unk8);                                   // 0x6c11cb
    virtual int SetLimits();                                                        // 0x6b635b
    virtual int CheckValues();                                                      // 0x6ba6fa
    virtual int Optimize();                                                         // 0x6c26ca
    virtual int unk_1c_method();                                                    // 0x6c2820
    virtual int IsSourceModifier(unsigned int code);                                // 0x6b6379
    int SetName(const char *name);                                                  // 0x6b62ff

    int unk_28;
    int unk_2c;
    int unk_30;
    int unk_34;
    int unk_38;
    int unk_3c;
    int unk_40;
    int unk_44;
    char *Name;
    int unk_4c;
    int unk_50;
    int unk_54;
    int unk_58;
    int unk_5c;
    int unk_60;
    int unk_64;
    int unk_68;
    unsigned int unk_6c;
    unsigned int unk_70;
    int unk_74;
    unsigned int unk_78;
    int unk_7c;
    int unk_80;
    int unk_84;
    int unk_88;
    int unk_8c;
    unsigned int Flags;
};

#endif // CAMPAIGN_LIB_D3DX_SHADER_PROGRAM_H
