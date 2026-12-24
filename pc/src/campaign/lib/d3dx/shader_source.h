// shader_source.h -- the text of a D3DX 9 shader: its memory, its messages and its tokens
//
// Every name is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_SOURCE_H
#define CAMPAIGN_LIB_D3DX_SHADER_SOURCE_H

#include "shader_nodes.h"

struct ShaderMemoryBlock {
    ShaderMemoryBlock *Next;
};

// Memory that lives until its owner goes.
class CShaderMemory {
public:
    CShaderMemory();                    // 0x684e34
    ~CShaderMemory();                   // 0x684e3a
    void *Allocate(unsigned int size);  // 0x684e57
    void Free(void *data);              // 0x684e79

    ShaderMemoryBlock *First;
};

struct ShaderMessage {
    ShaderMessage *Next;
    char Text[1];
};

// What is to happen with a warning: its level in the lowest four bits, and two flags.
enum WarningState {
    WARNING_LEVEL = 0xf,
    WARNING_ONCE = 0x10,
    WARNING_SHOWN = 0x20,
    WARNING_AS_ERROR = 0xf,
    WARNING_DEFAULT = 0xff
};

// Collects the messages of one compilation.
class CShaderErrors {
public:
    CShaderErrors();                                                                // 0x684ea1
    ~CShaderErrors();                                                               // 0x684ec1
    int SetWarningLevel(unsigned int level);                                        // 0x684ef0
    int FindWarning(unsigned int number, unsigned int *index);                      // 0x684f08
    int AddMessage(const char *text);                                               // 0x685049
    int GetMessages(ID3DXBuffer **messages);                                        // 0x68509f
    int GetErrorCount();                                                            // 0x685108
    int SetWarning(unsigned int number, unsigned int state);                        // 0x6855c0
    int Error(const ShaderToken *token, int number, const char *format, ...);       // 0x685628
    int Warning(const ShaderToken *token, int number, const char *format, ...);     // 0x6856f1
    void Unexpected(int number, const ShaderToken *token);                          // 0x685852

    ShaderMessage *Last;
    unsigned int Length;
    int ErrorCount;
    int WarningCount;
    unsigned int WarningLevel;
    unsigned int Count;         // of the warnings below, which stand in the order of their numbers
    unsigned int *Numbers;
    unsigned int *States;
};

enum LexerFlags {
    LEXER_ASSEMBLY = 0x2,       // ';' starts a comment and "vs.1.1" is one token
    LEXER_ESCAPES = 0x4,        // '\' starts an escape sequence
    LEXER_INCLUDE_NAME = 0x8    // '<' starts the name of a file
};

// Cuts a text into tokens.
class CShaderLexer {
public:
    CShaderLexer();                                                                 // 0x685110
    ~CShaderLexer();                                                                // 0x68512a
    int Open(const char *text, unsigned int size, const char *file, int line, CShaderMemory *memory,
        CShaderErrors *errors);                                                     // 0x68512b
    int SkipToEndOfLine();                                                          // 0x685193
    int ReadFloat(const char *text, double *value);                                 // 0x6851ec
    int ReadName(const char *text, const char **name);                              // 0x685368
    int ReadSymbol(const char *text, char *symbol);                                 // 0x6853e7
    int ReadFloatSuffix(const char *text, int *type);                               // 0x6854f3
    int ReadIntegerSuffix(const char *text, int *type);                             // 0x685539
    int SkipSpace();                                                                // 0x685995
    int ReadHexadecimal(const char *text, int *value);                              // 0x685ac5
    int ReadOctal(const char *text, int *value);                                    // 0x685b6a
    int ReadDecimal(const char *text, int *value);                                  // 0x685be6
    int ReadCharacter(const char *text, int *value);                                // 0x685c87
    int ReadVersion(const char *text, int *version);                                // 0x685e1d
    int ReadCharacterLiteral(const char *text, int *value);                         // 0x685f20
    int ReadString(const char *text, const char **string);                          // 0x685f5f
    int NextToken(unsigned int flags, ShaderToken *token);                          // 0x686042

    const char *Position;
    const char *End;
    ShaderToken Place;
    unsigned int Flags;
    CShaderMemory *Memory;
    CShaderErrors *Errors;
};

#endif // CAMPAIGN_LIB_D3DX_SHADER_SOURCE_H
