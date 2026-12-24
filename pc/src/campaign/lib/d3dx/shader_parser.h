// shader_parser.h -- the D3DX 9 shader compiler's parser: turns productions of the grammar into
// nodes
//
// Every name of a class, a member or a method is invented: the library keeps none. What they say
// comes from the
// messages that the methods print and from the nodes they build.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_PARSER_H
#define CAMPAIGN_LIB_D3DX_SHADER_PARSER_H

#include "shader_nodes.h"
#include "shader_tokenizer.h"

// Windows' own answer for "done, but with nothing to show for it".
#define S_FALSE 1
#define D3DERR_INVALIDCALL 0x8876086c

// How wide a base type is and with which others it goes together: 1 bool, 2 signed, 4 unsigned,
// 8 fractions, 16 objects. The table stands at 0x1116b380.
struct BaseTraits {
    unsigned int Size;
    unsigned int Groups;
};
extern const BaseTraits TypeTraits[BASE_COUNT];

// The symbols that the lexer hands to the grammar; single characters stand for themselves.
enum GrammarSymbol {
    SYMBOL_END = -1,
    SYMBOL_ASM = 0x101,
    SYMBOL_ASM_FRAGMENT,
    SYMBOL_BOOL,
    SYMBOL_COLUMN_MAJOR,
    SYMBOL_COMPILE,
    SYMBOL_COMPILE_FRAGMENT,
    SYMBOL_CONST,
    SYMBOL_DECL,
    SYMBOL_DOUBLE,
    SYMBOL_DO,
    SYMBOL_ELSE,
    SYMBOL_EXTERN,
    SYMBOL_FALSE,
    SYMBOL_FLOAT,
    SYMBOL_FOR,
    SYMBOL_HALF,
    SYMBOL_IF,
    SYMBOL_IN,
    SYMBOL_INLINE,
    SYMBOL_INOUT,
    SYMBOL_INT,
    SYMBOL_MATRIX,
    SYMBOL_OUT,
    SYMBOL_PASS,
    SYMBOL_PIXELFRAGMENT,
    SYMBOL_PIXELSHADER,
    SYMBOL_REGISTER,
    SYMBOL_RETURN,
    SYMBOL_ROW_MAJOR,
    SYMBOL_SAMPLER,
    SYMBOL_SAMPLER_1D,
    SYMBOL_SAMPLER_2D,
    SYMBOL_SAMPLER_3D,
    SYMBOL_SAMPLER_CUBE,
    SYMBOL_SAMPLER_STATE,
    SYMBOL_SHARED,
    SYMBOL_STATIC,
    SYMBOL_STRING,
    SYMBOL_STRUCT,
    SYMBOL_TECHNIQUE,
    SYMBOL_TEXTURE,
    SYMBOL_TEXTURE_1D,
    SYMBOL_TEXTURE_2D,
    SYMBOL_TEXTURE_3D,
    SYMBOL_TEXTURE_CUBE,
    SYMBOL_TRUE,
    SYMBOL_TYPEDEF,
    SYMBOL_UNIFORM,
    SYMBOL_VECTOR,
    SYMBOL_VERTEXFRAGMENT,
    SYMBOL_VERTEXSHADER,
    SYMBOL_VOID,
    SYMBOL_VOLATILE,
    SYMBOL_WHILE,
    SYMBOL_INCREMENT,
    SYMBOL_DECREMENT,
    SYMBOL_LESS_EQUAL,
    SYMBOL_GREATER_EQUAL,
    SYMBOL_EQUAL,
    SYMBOL_NOT_EQUAL,
    SYMBOL_AND,
    SYMBOL_OR,
    SYMBOL_MULTIPLY_ASSIGN,
    SYMBOL_DIVIDE_ASSIGN,
    SYMBOL_MODULO_ASSIGN,
    SYMBOL_ADD_ASSIGN,
    SYMBOL_SUBTRACT_ASSIGN,
    SYMBOL_INTEGER,
    SYMBOL_UNSIGNED,
    SYMBOL_BOOLEAN,
    SYMBOL_HALF_NUMBER,
    SYMBOL_FLOAT_NUMBER,
    SYMBOL_DOUBLE_NUMBER,
    SYMBOL_NUMBER,
    SYMBOL_STRING_LITERAL,
    SYMBOL_TYPE_NAME,
    SYMBOL_NAME,
    SYMBOL_UNKNOWN
};

// How messages call the kinds of declarations (0x1116b684): "type", "variable", "function",
// "techinque" (the library's own spelling) and "pass".
extern const char *const DeclarationNames[5];

// The functions that the language itself brings along, in the order of their numbers. The table
// at 0x11167dc8 has the names of most of them. It leaves out the four that end in GRADIENT as
// well as DDX, DDY, DST and FWIDTH; those names were guessed from their neighbours.
enum Intrinsic {
    INTRINSIC_ABS,
    INTRINSIC_ACOS,
    INTRINSIC_ALL,
    INTRINSIC_ANY,
    INTRINSIC_ASIN,
    INTRINSIC_ATAN,
    INTRINSIC_ATAN2,
    INTRINSIC_CEIL,
    INTRINSIC_CLAMP,
    INTRINSIC_CLIP,
    INTRINSIC_COS,
    INTRINSIC_COSH,
    INTRINSIC_CROSS,
    INTRINSIC_DDX,
    INTRINSIC_DDY,
    INTRINSIC_DEGREES,
    INTRINSIC_DETERMINANT,
    INTRINSIC_DISTANCE,
    INTRINSIC_DOT,
    INTRINSIC_DST,
    INTRINSIC_EXP,
    INTRINSIC_EXP2,
    INTRINSIC_FACEFORWARD,
    INTRINSIC_FLOOR,
    INTRINSIC_FMOD,
    INTRINSIC_FRAC,
    INTRINSIC_FREXP,
    INTRINSIC_FWIDTH,
    INTRINSIC_ISFINITE,
    INTRINSIC_ISINF,
    INTRINSIC_ISNAN,
    INTRINSIC_LDEXP,
    INTRINSIC_LENGTH,
    INTRINSIC_LERP,
    INTRINSIC_LIT,
    INTRINSIC_LOG,
    INTRINSIC_LOG10,
    INTRINSIC_LOG2,
    INTRINSIC_MAX,
    INTRINSIC_MIN,
    INTRINSIC_MODF,
    INTRINSIC_MUL_SCALARS,
    INTRINSIC_MUL_SCALAR_VECTOR,
    INTRINSIC_MUL_SCALAR_MATRIX,
    INTRINSIC_MUL_VECTOR_SCALAR,
    INTRINSIC_MUL_VECTORS,
    INTRINSIC_MUL_VECTOR_MATRIX,
    INTRINSIC_MUL_MATRIX_SCALAR,
    INTRINSIC_MUL_MATRIX_VECTOR,
    INTRINSIC_MUL_MATRICES,
    INTRINSIC_NOISE,
    INTRINSIC_NORMALIZE,
    INTRINSIC_POW,
    INTRINSIC_RADIANS,
    INTRINSIC_REFLECT,
    INTRINSIC_REFRACT,
    INTRINSIC_ROUND,
    INTRINSIC_RSQRT,
    INTRINSIC_SATURATE,
    INTRINSIC_SIGN,
    INTRINSIC_SIN,
    INTRINSIC_SINCOS,
    INTRINSIC_SINH,
    INTRINSIC_SMOOTHSTEP,
    INTRINSIC_SQRT,
    INTRINSIC_STEP,
    INTRINSIC_TAN,
    INTRINSIC_TANH,
    INTRINSIC_TEX_1D,
    INTRINSIC_TEX_1D_GRADIENT,
    INTRINSIC_TEX_1D_PROJ,
    INTRINSIC_TEX_1D_BIAS,
    INTRINSIC_TEX_2D,
    INTRINSIC_TEX_2D_GRADIENT,
    INTRINSIC_TEX_2D_PROJ,
    INTRINSIC_TEX_2D_BIAS,
    INTRINSIC_TEX_3D,
    INTRINSIC_TEX_3D_GRADIENT,
    INTRINSIC_TEX_3D_PROJ,
    INTRINSIC_TEX_3D_BIAS,
    INTRINSIC_TEX_CUBE,
    INTRINSIC_TEX_CUBE_GRADIENT,
    INTRINSIC_TEX_CUBE_PROJ,
    INTRINSIC_TEX_CUBE_BIAS,
    INTRINSIC_TRANSPOSE,
    INTRINSIC_COLOR_TO_BYTES
};

// One parameter of an intrinsic function, or its name and result. A class or a base number says
// which parameters must agree; Classes and Bases list what is allowed and end in CLASS_COUNT or
// BASE_COUNT. A negative number of rows or columns is the complement of a shared size.
struct ShaderIntrinsicParameter {
    const char *Name;
    int Usage;
    int ClassIndex;
    const int *Classes;
    int BaseIndex;
    const int *Bases;
    int Rows;
    int Columns;
};
struct ShaderIntrinsic {
    int Id;
    ShaderIntrinsicParameter Parameters[5];
};
extern const ShaderIntrinsic Intrinsics[78];                                        // 0x11167dc8

class CShaderParser;

class CShaderComment;
struct ShaderConstantInfo;

// Finds what a name of the shader stands for while an asm block is read (0x6b44cf).
class CShaderNameLookup {
public:
    CShaderNameLookup(CShaderParser *parser, CNodeScope *scope);
    int FindConstant(const ShaderToken *token, const char *name, unsigned int *count);  // 0x6b4596
    int AddConstant(CShaderComment *comment, ShaderConstantInfo *info, const char *name,
        unsigned int index, unsigned int version);                                  // 0x6b474d

    CShaderParser *Parser;
    CNodeScope *Scope;
};

// Translates an asm block (0x68658f, 0x688a07, 0x689655).
class CShaderAssembler {
public:
    CShaderAssembler();
    ~CShaderAssembler();
    int Assemble(CShaderTokenizer *tokenizer, unsigned int flags, CShaderNameLookup *lookup,
        ID3DXBuffer **code);

    int unk_0[32];
};

// A shader model: "vs_1_1" is 0xfffe0101. The table with them stands at 0x11162c98.
struct ShaderProfile {
    const char *Name;
    unsigned int Version;
    unsigned int Flags;
};

int FindProfile(const char *name, unsigned int flags, ShaderProfile *profile);      // 0x67cf32

class CShaderParser {
public:
    CNode *CheckProduction(CNode *node);                                            // 0x6c2b6f
    int PushScope(int scope, int context);                                          // 0x6c2ba0
    int PopScope();                                                                 // 0x6c2c00
    int Declare(CNodeDeclaration *declaration, int bRedefine);                      // 0x6c2c80
    int PopUsage();                                                                 // 0x6c2e67
    CNodeUsage *TopUsage();                                                         // 0x6c2e83
    int SetConst(CNode *type, int bConst);                                          // 0x6c2e8f
    int MergeUsage(CNodeUsage *usage, CNodeUsage *other);                           // 0x6c2f22
    int IsConst(CNode *type);                                                       // 0x6c2fad
    int IsScalar(CNode *type);                                                      // 0x6c301b
    int IsNumeric(CNode *type);                                                     // 0x6c303a
    unsigned int CountComponents(CNode *type);                                      // 0x6c30ac
    int TypesEqual(CNode *first, CNode *second);                                    // 0x6c3135
    unsigned int PrintType(char *buffer, unsigned int size, CNode *type);           // 0x6c31e3
    int GetComponentType(CNode *type, unsigned int index, CNodeType *component);    // 0x6c34a6
    int PromoteBase(CNode *first, CNode *second, int *base);                        // 0x6c356e
    CNode *CheckLiteral(CNode *literal);                                            // 0x6c3723
    unsigned int SetValueTypes(CNode *type, ShaderValue *values);                   // 0x6c3763
    int ValueToDouble(double *number, const ShaderValue *value,
        const ShaderToken *token);  // 0x6c38a3
    int IsReadOnly(CNode *node);                                                // 0x6c3905
    int IsConstantExpression(CNode *node);                                          // 0x6c397c
    void SetDimensions(CNode *node);                                                // 0x6c3a92
    CNode *MakeStatement(CNode *expression);                                        // 0x6c3ad5
    CNode *MakeLoop(CNode *first, CNodeExpression *condition, CNode *step,
        CNode *body);  // 0x6c3b3c
    CNode *SkipLine();                                                              // 0x6c3c2c
    CNode *ParseAssembly(int bLookUp);                                              // 0x6c3c45
    CNode *PasteName(CNode *number, CNode *name);                                   // 0x6c3ce6
    int CompareSignatures(CNodeFunction *function, CNodeToken *profile, CNode *parameters,
        int unk4);                                                                  // 0x6c4455
    unsigned int ConversionCost(CNode *to, CNode *from);                            // 0x6c4562
    int ApplyUsage(CNodeUsage *usage, CNode *type);                                 // 0x6c4677
    int IsConvertible(CNode *to, CNode *from, int bImplicit);                       // 0x6c4726
    void ConversionError(const ShaderToken *token, const char *name, CNode *to, CNode *from,
        int bExplicit);                                                             // 0x6c4a54
    int CommonType(CNode *first, CNode *second, CNode **left, CNode **right,
        CNode **result);  // 0x6c4afb
    CNode *MakeConstant(int base, int integer, double number,
        const ShaderToken *token);                                                  // 0x6c4bfd
    CNode *MakeLiteral(CNode *token);                                               // 0x6c4d21
    CNode *MakeString(CNode *token);                                                // 0x6c4da0
    CNode *MakeValueList(CNode *node, CNode *values);                               // 0x6c4eec
    CNode *MakeShader(CNode *node);                                                 // 0x6c5484
    CNode *MakeSampler(CNode *states);                                              // 0x6c55bc
    int ConvertValue(ShaderValue *to, const ShaderValue *from,
        const ShaderToken *token);  // 0x6c569e
    int MatchFunction(CNodeFunction *function, CNodeToken *profile, CNode *arguments,
        int flags);  // 0x6c588b
    int ValueToInteger(int *integer, const ShaderValue *value,
        const ShaderToken *token);  // 0x6c57c3
    int SetValue(ShaderValue *value, double number, const ShaderToken *token);      // 0x6c5820
    int PushUsage(CNode *usage);                                                    // 0x6c5a58
    int FindIntrinsic(const ShaderToken *name, CNode *arguments, CNode **found,
        CNode **values);  // 0x6c3ddb
    CNode *MakeMember(CNode *left, CNode *name);                                    // 0x6c4fe3
    int LookUp(int declaration, const ShaderToken *name, CNode *profile, CNode *arguments,
        CNodeScope *scope, int flags, CNode **found,
            CNode **values);                                  // 0x6c6ecf
    CNode *MakeVariable(CNode *node, CNodeVariable *variable);                      // 0x6c766e
    CNode *MakeCast(CNode *type, CNode *value, int bConstructor, int bImplicit);    // 0x6c778e
    CNode *MakeConditional(CNode *condition, CNode *positive, CNode *negative);     // 0x6c79dc
    int EvaluateIntrinsic(CNodeExpression *expression, ShaderValue *values);        // 0x6c5adb
    int Evaluate(CNodeExpression *expression, ShaderValue *values);                 // 0x6c7db0
    CNode *MakeTest(CNodeExpression *condition, CNode *positive, CNode *negative);  // 0x6c85da
    CNode *DeclareFunction(CNode *name, CNode *parameters, CNode *semantic);        // 0x6c91f3
    CNode *Fold(CNode *node);                                                       // 0x6c95a3
    int EvaluateDimension(CNode *node, unsigned int *dimension);                    // 0x6c96d4
    CNode *DeclareTypes(CNode *type, CNode *names);                                 // 0x6c973b
    CNode *DeclareType(CNode *type, CNode *name);                                   // 0x6c98f9
    CNode *MakeVectorType(CNodeType *base, CNode *columns);                         // 0x6c994a
    CNode *MakeMatrixType(CNodeType *base, CNode *rows, CNode *columns);            // 0x6c99cf
    CNode *MakeArrayType(CNode *type, CNode *dimension);                            // 0x6c9a77
    CNode *MakeIndex(CNode *left, CNode *right);                                    // 0x6c9aef
    CNode *MakeOperator(int operation, CNode *left, CNode *right, int bLeftFirst);  // 0x6c9d1a
    CNode *MakeReturn(CNode *value);                                                // 0x6ca1a0
    CNode *MakeCall(CNode *name, CNode *arguments, int bCompile);                   // 0x6cac34
    CNode *MakeCompile(CNode *profile, CNode *function, CNode *arguments,
        int bFragment);  // 0x6cb0ff
    int NextSymbol();                                                               // 0x6c8703
    CNode *DeclareVariable(CNode *name, CNode *dimensions, CNode *semantics,
        CNode *value);                                                              // 0x6ca266
    void Production(unsigned int production, unsigned int count);                   // 0x6cb2e3
    int Parse(CShaderTokenizer *tokenizer, unsigned int flags, CNode **program);    // 0x6cd995

    unsigned int Flags;
    CShaderTokenizer *Tokenizer;
    CNode *Stack;
    CNodeScope *Scope;
    CNode *Usages;
    CNodeFunction *Function;
    int LastContext;
    int unk_1c;
    ShaderToken Token;
    int bError;
    int bFatal;
    int bStates;
    int NextId;
    int Techniques;
    int FunctionCount;
    int NextComponent;
};

// These four take a message in the way of printf.
void SyntaxError(CShaderParser *parser, const char *format, ...);                   // 0x6c294c
void ErrorAt(CShaderParser *parser, const ShaderToken *token, int number, const char *format, ...);
void WarningAt(CShaderParser *parser, const ShaderToken *token, int number, const char *format,
    ...);
void FatalErrorAt(CShaderParser *parser, const ShaderToken *token, int number, const char *format,
    ...);

#endif // CAMPAIGN_LIB_D3DX_SHADER_PARSER_H
