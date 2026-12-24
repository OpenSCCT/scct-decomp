// shader_assembler.h -- turns the text of a shader in assembly language into its tokens
//
// Every name of a class or a member is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_ASSEMBLER_H
#define CAMPAIGN_LIB_D3DX_SHADER_ASSEMBLER_H

#include "name_table.h"
#include "shader_nodes.h"
#include "shader_source.h"

class CNodeCode;
class CNodeRegister;
class CShaderNameLookup;
class CShaderTokenizer;
class IShaderValidator;

// The shader versions, in the order of the columns of the two tables below.
enum ShaderModel {
    MODEL_UNKNOWN = -1,
    MODEL_VS_1_1,
    MODEL_VS_2_0,
    MODEL_VS_2_X,
    MODEL_VS_2_SW,
    MODEL_VS_3_0,
    MODEL_VS_3_SW,
    MODEL_PS_1_1,
    MODEL_PS_1_2,
    MODEL_PS_1_3,
    MODEL_PS_1_4,
    MODEL_PS_2_0,
    MODEL_PS_2_X,
    MODEL_PS_2_SW,
    MODEL_PS_3_0,
    MODEL_PS_3_SW,
    MODEL_COUNT
};

// The instructions that the assembler treats in a special way.
enum ShaderOpcode {
    OPCODE_ADD = 0x2,
    OPCODE_SUB = 0x3,
    OPCODE_RCP = 0x6,
    OPCODE_RSQ = 0x7,
    OPCODE_EXP = 0xe,
    OPCODE_LOG = 0xf,
    OPCODE_M4X4 = 0x14,
    OPCODE_M4X3 = 0x15,
    OPCODE_M3X4 = 0x16,
    OPCODE_M3X3 = 0x17,
    OPCODE_M3X2 = 0x18,
    OPCODE_CALL = 0x19,
    OPCODE_CALLNZ = 0x1a,
    OPCODE_RET = 0x1c,
    OPCODE_LABEL = 0x1e,
    OPCODE_DCL = 0x1f,
    OPCODE_IF = 0x28,
    OPCODE_IFC = 0x29,
    OPCODE_BREAK = 0x2c,
    OPCODE_BREAKC = 0x2d,
    OPCODE_DEFB = 0x2f,
    OPCODE_DEFI = 0x30,
    OPCODE_TEXLD = 0x42,
    OPCODE_EXPP = 0x4e,
    OPCODE_LOGP = 0x4f,
    OPCODE_DEF = 0x51,
    OPCODE_DSX = 0x5b,
    OPCODE_DSY = 0x5c,
    OPCODE_SETP = 0x5e
};

// What happens to a register before an instruction reads it.
enum SourceModifier {
    MODIFIER_NONE = 0x0,
    MODIFIER_NEGATE = 0x1000000,
    MODIFIER_BIAS = 0x2000000,
    MODIFIER_NEGATE_BIAS = 0x3000000,
    MODIFIER_SIGN = 0x4000000,
    MODIFIER_NEGATE_SIGN = 0x5000000,
    MODIFIER_COMPLEMENT = 0x6000000,
    MODIFIER_DOUBLE = 0x7000000,
    MODIFIER_NEGATE_DOUBLE = 0x8000000,
    MODIFIER_DIVIDE_Z = 0x9000000,
    MODIFIER_DIVIDE_W = 0xa000000,
    MODIFIER_ABSOLUTE = 0xb000000,
    MODIFIER_NEGATE_ABSOLUTE = 0xc000000,
    MODIFIER_NOT = 0xd000000
};

// What happens to the result of an instruction.
enum ResultModifier {
    RESULT_SATURATE = 0x100000,
    RESULT_PARTIAL = 0x200000,
    RESULT_CENTROID = 0x400000,
    RESULT_TIMES_2 = 0x1000000,
    RESULT_TIMES_4 = 0x2000000,
    RESULT_TIMES_8 = 0x3000000,
    RESULT_EIGHTH = 0xd000000,
    RESULT_QUARTER = 0xe000000,
    RESULT_HALF = 0xf000000
};

// The kind of texture that a sampler is declared for.
enum TextureKind {
    TEXTURE_2D = 0x10000000,
    TEXTURE_CUBE = 0x18000000,
    TEXTURE_VOLUME = 0x20000000
};

// The comparison of an instruction such as "if_gt".
enum ShaderComparison {
    COMPARE_GREATER = 1,
    COMPARE_EQUAL,
    COMPARE_GREATER_EQUAL,
    COMPARE_LESS,
    COMPARE_NOT_EQUAL,
    COMPARE_LESS_EQUAL
};

enum AssemblerFlags {
    ASSEMBLER_DEBUG = 0x1,          // the result holds file names and line numbers
    ASSEMBLER_NO_VALIDATION = 0x4
};

// What a vertex or a register of the shader holds.
enum ShaderSemantic {
    SEMANTIC_POSITION,
    SEMANTIC_BLENDWEIGHT,
    SEMANTIC_BLENDINDICES,
    SEMANTIC_NORMAL,
    SEMANTIC_PSIZE,
    SEMANTIC_TEXCOORD,
    SEMANTIC_TANGENT,
    SEMANTIC_BINORMAL,
    SEMANTIC_TESSFACTOR,
    SEMANTIC_POSITIONT,
    SEMANTIC_COLOR,
    SEMANTIC_FOG,
    SEMANTIC_DEPTH,
    SEMANTIC_SAMPLE
};

int ParseSemantic(const char *name, unsigned char *semantic, unsigned char *index); // 0x6861ae

// The registers of a fragment. They get their numbers when fragments are linked, so the names
// stand here.
class CFragmentRegisters {
public:
    CFragmentRegisters();                                                           // 0x688181
    int FindRegister(CShaderErrors *errors, CShaderNameLookup *lookup, const ShaderToken *token,
        const char *name, CNodeRegister *relative, int *registerType, unsigned int *modifier,
        unsigned int *index);                                                       // 0x6881c8

    CNameTable Constants;
    CNameTable Inputs;
    CNameTable Temporaries;
    unsigned int NextConstant;
    unsigned int InputCount;
    unsigned int TemporaryCount;
    unsigned int ConstantCount;
};

class CShaderAssembler {
public:
    CShaderAssembler();                                                             // 0x68658f
    ~CShaderAssembler();                                                            // 0x688a07
    int Assemble(CShaderTokenizer *tokenizer, unsigned int flags, CShaderNameLookup *lookup,
        ID3DXBuffer **code);                                                        // 0x689655

    CNode *CheckProduction(CNode *node);                                            // 0x6866d5
    int ReadInstruction(const ShaderToken *token);                                  // 0x68670a
    unsigned int ReadMask(const ShaderToken *token);                                // 0x68709e
    unsigned int ReadSwizzle(const ShaderToken *token);                             // 0x687151
    int Validate(const ShaderToken *place);                                         // 0x68720b
    int Reserve(unsigned int count);                                                // 0x68725b
    int WriteWord(unsigned int word);                                               // 0x6872d9
    int WriteInstruction(CNodeCode *instruction);                                   // 0x6872fd
    int WriteFragmentInfo();                                                        // 0x687b23
    int WriteDebugInfo();                                                           // 0x687d43
    int CreateBuffer(ID3DXBuffer **buffer);                                         // 0x688095
    int NextSymbol();                                                               // 0x68840f
    CNode *ReadRegister(const ShaderToken *token, CNodeRegister *relative);         // 0x6884eb
    void Production(unsigned int rule, unsigned int count);                         // 0x688a41

    CShaderErrors *Errors;
    CShaderTokenizer *Tokenizer;
    IShaderValidator *Validator;
    int unk_c;
    ShaderToken Token;
    const ShaderToken *Place;       // of the words that the validator looks at
    CNodeList *Stack;
    int Model;
    unsigned int Flags;
    int Opcode;                     // what ReadInstruction found
    unsigned int Modifiers;
    unsigned int Controls;
    int bError;
    int bFatal;
    int ErrorNumber;                // says more about the next syntax error
    unsigned int *Code;
    unsigned int CodeCount;
    unsigned int CodeCapacity;
    unsigned int ValidCount;
    unsigned int CommentCount;
    const char *Text;
    unsigned int TextLength;
    const char *EntryPoint;
    CFragmentRegisters *Registers;  // only a fragment has them
    CShaderNameLookup *Lookup;
};

// What the grammar of the assembly language knows. The names of instructions fall into groups by
// what follows them.
enum AssemblerSymbol {
    ASSEMBLER_ENTRYPOINT = 0x101,
    ASSEMBLER_NO_OPERANDS,
    ASSEMBLER_ONE_OPERAND,
    ASSEMBLER_TWO_OPERANDS,
    ASSEMBLER_THREE_OPERANDS,
    ASSEMBLER_FOUR_OPERANDS,
    ASSEMBLER_FIVE_OPERANDS,
    ASSEMBLER_DEFINE_FLOAT,
    ASSEMBLER_DEFINE_INTEGER,
    ASSEMBLER_DEFINE_BOOLEAN,
    ASSEMBLER_ONE_SOURCE,
    ASSEMBLER_TWO_SOURCES,
    ASSEMBLER_IDENTIFIER,
    ASSEMBLER_INTEGER,
    ASSEMBLER_FLOAT,
    ASSEMBLER_OTHER,
    ASSEMBLER_TRUE,
    ASSEMBLER_FALSE
};

// What the comment of a fragment starts with. The offsets count from the start of the comment.
struct FragmentInfo {
    unsigned int Size;
    unsigned int Creator;
    unsigned int unk_8;
    unsigned int ConstantCount;
    unsigned int Constants;
};

// What the comment with the debug information starts with.
struct DebugInfo {
    unsigned int Size;
    unsigned int Creator;
    unsigned int Text;
    unsigned int FileCount;
    unsigned int Files;
    unsigned int LineCount;
    unsigned int Lines;
    unsigned int unk_1c;
    unsigned int unk_20;
    unsigned int EntryPoint;
};
struct DebugLine {
    unsigned short Line;
    unsigned short File;
    unsigned int Offset;
};

extern const char *AssemblerName;                                                   // 0x111d98e0

void SyntaxError(CShaderAssembler *assembler, const char *format, ...);             // 0x6865ab

// One instruction, or one kind of register, of the assembly language. Limits tells for each shader
// model how many operands or registers there are; -1 stands for none.
struct AssemblerInstruction {
    const char *Name;
    int Opcode;
    unsigned int Limits[MODEL_COUNT];
};
struct AssemblerRegister {
    const char *Name;
    int Type;
    int Limits[MODEL_COUNT];
    int bScalar;
};
extern const AssemblerInstruction AssemblerInstructions[84];                        // 0x111641f0
extern const AssemblerInstruction ConditionalIf;                                    // 0x11165840
extern const AssemblerInstruction ConditionalBreak;                                 // 0x11165888
extern const AssemblerRegister AssemblerRegisters[21];                              // 0x111658d0

#endif // CAMPAIGN_LIB_D3DX_SHADER_ASSEMBLER_H
