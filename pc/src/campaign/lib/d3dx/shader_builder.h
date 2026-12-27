// shader_builder.h -- turns the syntax tree of a D3DX 9 shader into instructions for a target
//
// Every name of a class, a member or a method is invented: the library keeps none. What they say
// comes from the messages that the methods print and from what they do with the nodes.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_BUILDER_H
#define CAMPAIGN_LIB_D3DX_SHADER_BUILDER_H

#include "buffer.h"
#include "constant_table.h"
#include "shader_nodes.h"
#include "shader_program.h"
#include "shader_tokenizer.h"

// What the instructions do, as Evaluate computes them. The number of components stands in the low
// 24 bits of a code.
enum ShaderOperation {
    DO_MOVE = 0x10000000,
    DO_NEGATE = 0x11000000,
    DO_RECIPROCAL = 0x12000000,
    DO_FRACTION = 0x13000000,
    DO_EXPONENT = 0x14000000,           // two to the power of the operand
    DO_LOGARITHM = 0x15000000,
    DO_SQUARE_ROOT = 0x16000000,
    DO_SINE = 0x17000000,
    DO_COSINE = 0x18000000,
    DO_ARC_SINE = 0x19000000,
    DO_ARC_COSINE = 0x1a000000,
    DO_ARC_TANGENT = 0x1b000000,
    DO_CHANGE_X = 0x1c000000,           // always zero for constants
    DO_CHANGE_Y = 0x1d000000,
    DO_MINIMUM = 0x20000000,
    DO_MAXIMUM = 0x21000000,
    DO_LESS = 0x22000000,
    DO_NOT_LESS = 0x23000000,
    DO_ADD = 0x24000000,
    DO_MULTIPLY = 0x25000000,
    DO_ARC_TANGENT_2 = 0x26000000,
    DO_DOT = 0x30000000,
    DO_LIGHT = 0x33000000,              // the four numbers of "lit"
    DO_CHOOSE = 0x50000000              // by the sign of the first operand
};

class CShaderBuilder {
public:
    CShaderBuilder();                                                               // 0x689ac6
    ~CShaderBuilder();                                                              // 0x689adf
    int ClearValues(int *values, unsigned int count);                               // 0x689b07
    int PlaceValues(int typeClass, unsigned int rows, unsigned int columns, int flags, int *values,
        int variable, unsigned int *offset, CNode *semantic, unsigned int *count);  // 0x689b1f
    int KeepDefaults(CNodeVariable *variable);                                      // 0x689c6a
    int Evaluate(int value, double *number);                                        // 0x689d51
    int HaveSemantics(int *values, unsigned int count);                             // 0x68a2e3
    int IsColumnOrderBroken(int *values, int typeClass, unsigned int rows,
        unsigned int columns);                                                      // 0x68a31b
    int IsRowOrderBroken(int *values, int typeClass, unsigned int rows,
        unsigned int columns);                                                      // 0x68a403
    CNodeFunction *FindFunction(const char *name);                                  // 0x68a4f1
    CNodeFunction *FindFunction(CNode *ids, const char **name);                     // 0x68a605
    int BuildLoop(CNode *first, CNode *condition, CNode *step, CNode *body);        // 0x68a852
    int Emit(CNode *node, unsigned int code, int *results, int *first, int *second,
        unsigned int flags);                                                        // 0x68a8df
    unsigned int GetValueFlags(CNode *type, unsigned int *flags);                   // 0x68ad43
    int PlaceType(CNode *type, int *values, int variable, int unk_14, int bSampler,
        CNode *semantic, unsigned int *offset, unsigned int *count);                // 0x68ae9e
    int IsNumeric(CNode *type);                                                     // 0x68b0a6
    int EmitSineCosine(CNode *node, int *values, int *sines, int *cosines,
        unsigned int count);                                                        // 0x68b11c
    int EmitArcSineCosine(CNode *node, int *values, int *sines, int *cosines,
        unsigned int count);                                                        // 0x68b6d7
    int EmitArcTangent(CNode *node, int *values, int *divisors, int *results,
        unsigned int count);                                                        // 0x68bbf3
    int EmitSelect(CNode *node, int *results, int *second, int *first, int *condition,
        unsigned int count);                                                        // 0x68c426
    int BuildIf(CNode *condition, CNode *body, CNode *otherwise, int *values);      // 0x68c969
    int SetValueFlags(CNode *type, int *values, unsigned int count);                // 0x68c7bc
    int PlaceParameter(CNode *type, int *values, int variable, int unk_14, int bSampler,
        CNode *semantic, unsigned int *offset, CNode *inherited, CNode *registers,
        unsigned int *count);                                                       // 0x68c826
    int PlaceVariable(CNode *type, int *values, int variable, int unk_14, int bSampler,
        CNode *semantic, CNode *registers);                                         // 0x68cf51
    int PlaceNumbers(CNode *type, int *values, unsigned int count);                 // 0x68cfcb
    int BuildStatement(CNode *node);                                                // 0x68d09e
    int BuildIntrinsic(CNode *node, int *values);                                   // 0x68d3a8
    int BuildFunction(const char *name, CNodeFunction *function, CNode *arguments, int *values,
        int bMain, int bVariant);                                                   // 0x6928b3
    int BuildProgram();                                                             // 0x69327c
    int BuildExpression(CNode *node, int *values);                                  // 0x693376
    int BuildValues(CNode *node, int *values, unsigned int count);                  // 0x69530d
    int BuildResult(CNode *node);                                                   // 0x6954f5
    int Compile(CShaderTokenizer *tokenizer, CNode *program, const char *function, CNode *ids,
        CNode *expression, CNode *arguments, int unk_50, const char *profile, unsigned int flags,
        ID3DXBuffer **code, ID3DXConstantTable **table);                            // 0x6955e0
    int Compile(CShaderTokenizer *tokenizer, CNode *program, const char *function, int unk_50,
        const char *profile, unsigned int flags, ID3DXBuffer **code,
        ID3DXConstantTable **table);                                                // 0x69591b
    int Compile(CShaderTokenizer *tokenizer, CNode *program, CNode *ids, CNode *arguments,
        int unk_50, const char *profile, unsigned int flags, ID3DXBuffer **code,
        ID3DXConstantTable **table);                                                // 0x695960
    int CompileExpression(CShaderTokenizer *tokenizer, CNode *program, CNode *expression,
        const char *profile, unsigned int flags, ID3DXBuffer **code,
        ID3DXConstantTable **table);                                                // 0x69599b

    CShaderTokenizer *Tokenizer;
    CNode *Program;
    CShaderCompiler *Target;
    const char *Profile;
    unsigned int Version;
    unsigned int CompileFlags;
    int *Values;                // the value of each number of each variable
    int *Default;               // the values that stand where an expression leaves some out
    int One;
    int Zero;
    int MinusOne;
    int Condition;              // one where the statement is carried out
    int Visit;
    int bFailed;
    int bReturned;
    int unk_3c[5];
    int unk_50;
};

int BuilderError(CShaderBuilder *builder, CNode *node, int number, const char *format,
    ...);                                                                           // 0x68a71f
int BuilderWarning(CShaderBuilder *builder, CNode *node, int number, const char *format,
    ...);                                                                           // 0x68a795

#endif // CAMPAIGN_LIB_D3DX_SHADER_BUILDER_H
