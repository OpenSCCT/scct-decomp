// shader_tokenizer.h -- what the shader parser uses of the tokenizer and its error list
//
// The names are invented. The bodies (0x682484, 0x684dda, 0x684e57, 0x685628, 0x6856f1) lie in the
// lower half of D3DX.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_TOKENIZER_H
#define CAMPAIGN_LIB_D3DX_SHADER_TOKENIZER_H

#include "shader_nodes.h"

// Collects the messages of one compilation.
class CShaderErrors {
public:
    void Error(const ShaderToken *token, int number, const char *format, ...);      // 0x685628
    void Warning(const ShaderToken *token, int number, const char *format, ...);    // 0x6856f1

    unsigned int unk_0[8];
};

// Reads the source of a shader and hands out tokens.
class CShaderTokenizer {
public:
    int SetEndOfLine(int bEnable);      // 0x682484
    int NextToken(ShaderToken *token);  // 0x684ad7: after the directives of the preprocessor
    int SkipLine();                     // 0x684dda
    void *Allocate(unsigned int size);  // 0x684e57: memory that lives as long as the source

    unsigned int unk_0;
    CShaderErrors Errors;
    int DefaultTypeFlags;
};

#endif // CAMPAIGN_LIB_D3DX_SHADER_TOKENIZER_H
