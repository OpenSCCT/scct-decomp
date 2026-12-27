// shader_program.h -- the D3DX 9 shader compiler's own code: variables, values and instructions
//
// Every name of a class, a member or a method is invented: the library keeps none. What they say
// comes from what the methods do with the tables.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_PROGRAM_H
#define CAMPAIGN_LIB_D3DX_SHADER_PROGRAM_H

#include "shader_nodes.h"
#include "shader_tokenizer.h"

#define S_FALSE 1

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
    CODE_BINARY_22 = 0x22000000,
    CODE_BINARY_23 = 0x23000000,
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
    VALUE_LITERAL = 0x20,
    VALUE_KEPT = 0x40,              // the simpler instructions that stand for one keep this bit
    VALUE_COMPUTED = 0x80,          // Number holds what the instruction gives
    VALUE_HALF = 0x02000000,        // the type is half or an integer of 8 bits
    VALUE_SINGLE = 0x04000000,
    VALUE_DOUBLE = 0x08000000,
    VALUE_TRUTH = VALUE_HALF | VALUE_UP_TO_ONE | VALUE_NOT_NEGATIVE | VALUE_WHOLE | VALUE_ZERO_OR_ONE
};

// What a variable is for. The letters are the names that the compiler gives its own variables.
enum VariableFlags {
    VARIABLE_READ = 0x1,
    VARIABLE_WRITE = 0x2,
    VARIABLE_ADDRESS = 0x4,         // "a"
    VARIABLE_SET = 0x8,             // holds a number before the program starts
    VARIABLE_OUTPUT = 0x10,         // "o"
    VARIABLE_FIXED = 0x20,          // its registers have their place
    VARIABLE_SAMPLER = 0x40,        // "s"
    VARIABLE_LITERAL = 0x80,        // "l"
    VARIABLE_CONSTANT = 0x100,      // "c"
    VARIABLE_INDEXED = 0x200        // a register is chosen at run time
};

// A variable of the program: up to four components with a register.
class CCodeVariable {
public:
    CCodeVariable();                                                                // 0x6eb61e
    ~CCodeVariable();                                                               // 0x6eb621
    int Initialize(const char *name, unsigned int flags, unsigned int registers,
        unsigned int columns);     // 0x6eb622
    int Initialize(const CCodeVariable *source);                                    // 0x6eb668

    const char *Name;
    unsigned int Flags;
    unsigned int Registers;
    unsigned int Columns;
    unsigned int FirstRegister;
    int unk_14;
    unsigned int Target;
    int unk_1c;
    int *Writers;
    unsigned int FirstWrite;
    unsigned int FirstUse;
    unsigned int LastUse;
    int UseCount;
};

// One number that the program computes, reads or knows.
class CCodeValue {
public:
    CCodeValue();                                                                   // 0x6b5f6b
    ~CCodeValue();
    int Initialize(unsigned int variable, unsigned int reg, unsigned int component,
        double number);                                                             // 0x6b5f6f
    int Initialize(const CCodeValue *source);                                       // 0x6b5fca
    int CopyUse(const CCodeValue *source);                                          // 0x6b6063

    unsigned int Variable;
    unsigned int Address;
    unsigned int Register;
    unsigned int Component;
    double Number;
    unsigned int Flags;
    unsigned int Index;
    union {
        unsigned int Next;          // while the program is made smaller
        unsigned int Modifiers;     // while its tokens are written
    };
    int Source;
    int unk_28;
    unsigned int Instruction;
    unsigned int PreviousWriter;
    unsigned int NextWriter;
    unsigned int FirstUse;
    unsigned int LastUse;
    int UseCount;
    CNode *Node;
    int unk_48;
    CNode *Semantic;
    unsigned int Place;             // the kind of a fixed place, and its number above that
    unsigned int SemanticOffset;    // in numbers, where several registers share the name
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
    unsigned int NeedCount;
    int *Needs;
    unsigned int UserCount;
    int *Users;
    int bPlaced;
    unsigned int unk_28;
    int Priority;
    unsigned int Visit;
    CNode *Node;
};

// The three tables of a program.
class CCodeTables {
public:
    CCodeTables();                                                                  // 0x6b5411
    virtual ~CCodeTables();                                                         // 0x6b5998
    unsigned int GetValueCount();                                                   // 0x6b548f
    int AddVariable(CCodeVariable *variable);                                       // 0x6b5497
    int AddValue(CCodeValue *value);                                                // 0x6b554f
    int AddInstruction(CCodeInstruction *instruction);                              // 0x6b56b5
    int AddVariable(const char *name, unsigned int flags, unsigned int registers,
        unsigned int columns);  // 0x6b576d
    int AddValue(unsigned int variable, unsigned int reg, unsigned int component,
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

// Kind 0x11: an instruction with its registers.
class CNodeCode : public CNode {
public:
    CNodeCode();                                                                    // 0x6b5140
    CNodeCode(const ShaderToken *token, int opcode, int modifiers, int controls);  // 0x6b517c
    virtual ~CNodeCode();                                                           // 0x6b51cc
    virtual CNode *Copy();                                                          // 0x6b5213

    ShaderToken Token;
    int Opcode;
    int Modifiers;
    int Controls;
    CNode *Destination;
    CNode *Predicate;
    CNode *Sources[4];
    int bCoissue;
    int Offset;
};

// Kind 0x12: a register of the target.
class CNodeRegister : public CNode {
public:
    CNodeRegister();                                                                // 0x6b52d8
    CNodeRegister(int registerType, int modifier, int index, int bScalar_,
        CNode *relative);                                                               // 0x6b530b
    virtual ~CNodeRegister();                                                       // 0x6b5351
    virtual CNode *Copy();                                                          // 0x6b536f

    int RegisterType;
    unsigned int Modifier;
    unsigned int Index;
    int bScalar;
    unsigned int WriteMask;
    unsigned int Swizzle;
    CNode *Relative;
};

// What a target can do. The numbers name the bits whose meaning is not known.
struct TargetTraits {
    int bit_0 : 1;
    int bListedSwizzles : 1;        // only the listed swizzles exist
    int bit_2 : 1;
    int bit_3 : 1;
    int bit_4 : 1;
    int bit_5 : 1;
    int bit_6 : 1;
    int bit_7 : 1;
    int bit_8 : 1;
    int bit_9 : 1;
    int bit_10 : 1;
    int bit_11 : 1;
    int bit_12 : 1;
    int bit_13 : 1;
    int bit_14 : 1;
    int bit_15 : 1;
    int bit_16 : 1;
    int bit_17 : 1;
    int bit_18 : 1;
    int bKeepMoves : 1;             // a move onto itself is written
    int bit_20 : 1;
    int bPixelShader1 : 1;          // ps_1_1 to ps_1_4
    int bWholeColors : 1;           // color and alpha are written whole
    int bOneAddress : 1;            // the address register has one component
    int bit_24 : 1;
    int bit_25 : 1;
    int bit_26 : 1;
    int bit_27 : 1;
    int bit_28 : 1;
    int bit_29 : 1;
    int bit_30 : 1;
    int bit_31 : 1;
};

// Turns the nodes of a program into code and makes the code smaller.
class CShaderCompiler : public CCodeTables {
public:
    CShaderCompiler();                                                              // 0x6b629c
    virtual ~CShaderCompiler();                                                     // 0x6b62dd
    virtual int unk_4_method();                                                     // 0x6ba237
    virtual int ParseSemantic(CCodeValue *value, int bDeclared);                    // 0x6b62f7
    virtual int unk_c_method(int *unk4, int unk8);                                  // 0x6c11cb
    virtual int SetLimits();                                                        // 0x6b635b
    virtual int CheckValues();                                                      // 0x6ba6fa
    virtual int Optimize();                                                         // 0x6c26ca
    virtual int unk_1c_method();                                                    // 0x6c2820
    virtual int IsSourceModifier(unsigned int code);                                // 0x6b6379
    int SetName(const char *name);                                                  // 0x6b62ff
    int RemoveUnused();                                                             // 0x6b63af
    int RemoveNothing();                                                            // 0x6b67af
    int CountNeeds(CCodeInstruction *instruction, unsigned int *count,
        unsigned int visit);                                                        // 0x6b9041
    int CountShared(CCodeInstruction *instruction, unsigned int *count,
        unsigned int *shared, unsigned int visit);                                  // 0x6b909b
    int Place(unsigned int index, unsigned int *order, unsigned int *count);        // 0x6b9116
    int PlaceNumber(int *values, unsigned int reg, unsigned int component,
        unsigned int value);                                                        // 0x6b92a8
    int JoinVariables(unsigned int target, unsigned int flags,
        unsigned int excluded);                                                     // 0x6b9a1e
    int SortByComponent(int *values, unsigned int *order, unsigned int count,
        int bReset);                                                                // 0x6b9b3e
    int FindUses();                                                                 // 0x6b9c1d
    int ResetIndices();                                                             // 0x6ba186
    int ReplaceValues();                                                            // 0x6ba19f
    int Initialize(int unk28, CShaderErrors *errors, int version,
        unsigned int compileFlags);                                                 // 0x6ba330
    int Initialize(const CShaderCompiler *source);                                  // 0x6ba447
    int JoinOutputs();                                                              // 0x6ba960
    int MergeValues();                                                              // 0x6babd0
    int RemoveCopies();                                                             // 0x6badea
    int unk_6bb068();                                                               // 0x6bb068
    int unk_6bbbe1();                                                               // 0x6bbbe1
    int FoldAddresses();                                                            // 0x6bceb2
    int RemoveMoves();                                                              // 0x6bd1ae
    int RemoveUnusedValues();                                                       // 0x6bd40e
    unsigned int CountNumbers(CNode *type);                                         // 0x6c114f
    int unk_6c123a();                                                               // 0x6c123a
    int unk_6b8233();                                                               // 0x6b8233
    int SplitInstructions();                                                        // 0x6bdc96
    int unk_6be1ff();                                                               // 0x6be1ff
    int unk_6bf5d1();                                                               // 0x6bf5d1
    int OrderInstructions();                                                        // 0x6c0328
    int SortOperands();                                                             // 0x6c04f6
    int AssignRegisters(unsigned int variable, unsigned int limit, int bFinal);      // 0x6c0b76
    int unk_6c1cc8();                                                               // 0x6c1cc8
    int BalanceRegisters();                                                         // 0x6c21d4
    int FinishVariables();                                                          // 0x6c2499
    int FindNeeds();                                                                // 0x6b9f64
    int FoldConstants(CCodeInstruction *instruction, int unk_8);                    // 0x6b7abb
    int FitOperand(int *values, unsigned int count, unsigned int *used,
        unsigned int *registers, CCodeInstruction *instruction,
        unsigned int position);                                                     // 0x6b9302

    int unk_28;
    CShaderErrors *Errors;
    unsigned int Version;
    unsigned int CompileFlags;
    int bFailed;
    int bOptimized;
    int unk_40;
    int unk_44;
    char *Name;
    int NothingVariable;
    int LiteralVariable;
    int ConstantVariable;
    int InputVariable;
    int OutputVariable;
    int TemporaryVariable;
    int AddressVariable;
    int SamplerVariable;
    unsigned int unk_6c;
    unsigned int unk_70;
    int unk_74;
    unsigned int unk_78;
    unsigned int unk_7c;
    int unk_80;
    int unk_84;
    unsigned int unk_88;
    unsigned int unk_8c;
    union {
        unsigned int Flags;
        TargetTraits Traits;
    };
};

// 0x6ba23f
int CodeError(CShaderCompiler *compiler, CNode *node, int number, const char *format, ...);
int CodeWarning(CShaderCompiler *compiler, CNode *node, int number, const char *format,
    ...);                                                                           // 0x6ba2ae

#endif // CAMPAIGN_LIB_D3DX_SHADER_PROGRAM_H
