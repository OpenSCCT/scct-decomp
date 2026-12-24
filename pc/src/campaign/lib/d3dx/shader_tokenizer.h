// shader_tokenizer.h -- the preprocessor of the D3DX 9 shader compiler
//
// It hands out the tokens of a shader after the directives and the macros. Every name is invented:
// the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_TOKENIZER_H
#define CAMPAIGN_LIB_D3DX_SHADER_TOKENIZER_H

#include "shader_source.h"

struct ID3DXInclude;

// A macro that a program defines for the shader (public D3DX structure).
struct D3DXMACRO {
    const char *Name;
    const char *Definition;
};

// The symbols that the preprocessor hands to its grammar; single characters stand for themselves.
enum DirectiveSymbol {
    DIRECTIVE_DEFINE = 0x101,
    DIRECTIVE_UNDEF,
    DIRECTIVE_LINE,
    DIRECTIVE_INCLUDE,
    DIRECTIVE_ERROR,
    DIRECTIVE_IF,
    DIRECTIVE_IFDEF,
    DIRECTIVE_IFNDEF,
    DIRECTIVE_ELIF,
    DIRECTIVE_ELSE,
    DIRECTIVE_ENDIF,
    DIRECTIVE_IF_SKIPPED,       // any #if inside a part that is left out
    DIRECTIVE_ELIF_SKIPPED,     // an #elif whose condition does not matter any more
    DIRECTIVE_PRAGMA,
    DIRECTIVE_DEFINED,
    DIRECTIVE_LESS_EQUAL,
    DIRECTIVE_GREATER_EQUAL,
    DIRECTIVE_EQUAL,
    DIRECTIVE_NOT_EQUAL,
    DIRECTIVE_AND,
    DIRECTIVE_OR,
    DIRECTIVE_NAME,
    DIRECTIVE_INTEGER,
    DIRECTIVE_STRING,
    DIRECTIVE_UNKNOWN
};

class CShaderFile;
struct ShaderBlock;
struct ShaderMacro;

enum { MACRO_BUCKETS = 1 };

// Reads the source of a shader and hands out tokens.
class CShaderTokenizer : public CShaderMemory {
public:
    CShaderTokenizer();                                                             // 0x68233f
    ~CShaderTokenizer();                                                            // 0x6823e4
    int EnterBlock(unsigned int flags);                                             // 0x682484
    int GetPlace(const char **file, int *line);                                     // 0x6824c8
    int GetSource(const char **text, unsigned int *size);                           // 0x6824ed
    int NextSymbol();                                                               // 0x682526
    int SetPlace(int line, const char *file);                                       // 0x682904
    int IncludeFile();                                                              // 0x68292d
    int PrintError();                                                               // 0x682af5
    int BeginCondition(int bCondition);                                             // 0x682bcb
    int ElseCondition(int bCondition);                                              // 0x682c23
    int ElseCondition();                                                            // 0x682c96
    int EndCondition();                                                             // 0x682cf8
    int PragmaPackMatrix();                                                         // 0x682d48
    int PragmaWarning();                                                            // 0x682e65
    unsigned int HashName(const char *name);                                        // 0x6831fa
    int AddMacro(ShaderMacro *macro);                                               // 0x68320f
    int FindMacro(const char *name, CNodeToken **parameters,
                  CNodeToken **tokens);            // 0x68328c
    unsigned int Quote(const char *text, unsigned int length, char *buffer);        // 0x6832fd
    CNode *CheckProduction(CNode *node);                                            // 0x683362
    int DefineMacro(const char *name, int bParameters);                             // 0x683395
    int RemoveMacro(const char *name);                                              // 0x683603
    int Pragma();                                                                   // 0x683671
    int EvaluateName(const char *name);                                             // 0x6836eb
    int ExpandMacro(const ShaderToken *token, CNodeToken *parameters,
        CNodeToken *tokens);                                                        // 0x683751
    int DefineMacros(const D3DXMACRO *macros);                                      // 0x683e22
    void Production(unsigned int production, unsigned int count);                   // 0x684049
    int Open(const void *name, int bWide, const D3DXMACRO *macros,
        ID3DXInclude *include);                                                     // 0x6849a7
    int OpenResource(void *module, const void *name, int bWide, const D3DXMACRO *macros,
        ID3DXInclude *include);                                                     // 0x684a10
    int OpenMemory(const void *data, unsigned int size, const D3DXMACRO *macros,
        ID3DXInclude *include);                                                     // 0x684a75
    int NextToken(ShaderToken *token);                                              // 0x684ad7
    int LeaveBlock();                                                               // 0x684dda

    CShaderErrors Errors;
    int DefaultTypeFlags;
    int bNewLine;
    int bError;
    int bFatal;
    int bDirective;         // the next name is that of a directive
    int bActive;            // the text is compiled, not left out by an #if
    int bNextActive;        // the same behind the directive
    CNode *Stack;           // the values of the grammar
    CNodeToken *Pending;         // tokens of macros that come before the text
    ShaderBlock *Blocks;
    ShaderMacro *Macros[MACRO_BUCKETS];
    CShaderFile *Files;
    CShaderLexer *Lexer;
    ID3DXInclude *Include;
    ShaderToken Token;
    unsigned int Flags;
    char *Locale;
    unsigned int FloatControl;
};

void SyntaxError(CShaderTokenizer *tokenizer, const char *format, ...);             // 0x682858

#endif // CAMPAIGN_LIB_D3DX_SHADER_TOKENIZER_H
