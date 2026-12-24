// shader_file.h -- the files, macros and conditions of the D3DX 9 shader preprocessor
//
// Every name of a class or a member is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_FILE_H
#define CAMPAIGN_LIB_D3DX_SHADER_FILE_H

#include "mapped_file.h"
#include "shader_source.h"

// What a program can pass to open the files of an #include itself (public D3DX interface).
struct ID3DXInclude {
    virtual long __stdcall Open(int type, const char *name, const void *parent, const void **data,
        unsigned int *size) = 0;
    virtual long __stdcall Close(const void *data) = 0;
};

enum IncludeType {
    INCLUDE_LOCAL,      // #include "name"
    INCLUDE_SYSTEM      // #include <name>
};

struct ShaderMacro {
    ShaderMacro(const char *name, CNodeToken *parameters,
                CNodeToken *tokens);                // 0x681f50
    ~ShaderMacro();                                                                 // 0x681f6d

    const char *Name;
    CNodeToken *Parameters;
    CNodeToken *Tokens;
    ShaderMacro *Next;
};

// One #if and what became of it.
struct ShaderCondition {
    ShaderCondition(int bTaken, int bOuterActive);                                  // 0x681fbd
    ~ShaderCondition();                                                             // 0x681fd7

    int bTaken;             // one part has been compiled already
    int bOuterActive;       // the text around the #if is compiled
    int bElse;              // the #else has been read
    ShaderCondition *Next;
};

// A file that is being read.
class CShaderFile : public CShaderLexer {
public:
    CShaderFile();                                                                  // 0x68200b
    ~CShaderFile();                                                                 // 0x68203e
    int Open(const void *name, int bWide, CShaderMemory *memory, CShaderErrors *errors,
        ID3DXInclude *include, int type, const void *parent);                       // 0x6820af
    int OpenResource(void *module, const void *name, int bWide, CShaderMemory *memory,
        CShaderErrors *errors);                                                     // 0x682256
    int OpenMemory(const void *data, unsigned int size, CShaderMemory *memory,
        CShaderErrors *errors);                                                     // 0x6822bc

    ShaderCondition *Conditions;
    CD3DXFile File;
    CD3DXResource Resource;
    ID3DXInclude *Include;
    char *Name;
    char *Folder;
    const void *Data;
    unsigned int Size;
    CShaderFile *Next;
};

// How the tokens of a block in braces are read.
struct ShaderBlock {
    ShaderBlock(unsigned int flags);                                                // 0x6822f5
    ~ShaderBlock();                                                                 // 0x68230b

    unsigned int Flags;
    ShaderBlock *Next;
    int Depth;
};

#endif // CAMPAIGN_LIB_D3DX_SHADER_FILE_H
