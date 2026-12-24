// shader_comment.h -- builds a comment instruction of a shader out of pieces of data
//
// Every name is invented: the library keeps none.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_COMMENT_H
#define CAMPAIGN_LIB_D3DX_SHADER_COMMENT_H

#include "shader_parser.h"

enum CommentFlags {
    COMMENT_BORROWED = 0x1,     // the comment takes the data as it is and makes no copy
    COMMENT_SHARED = 0x2,       // the same data may be used again
    COMMENT_PACKED = 0x4,       // the data needs no boundary of four bytes
    COMMENT_OWNED = 0x8         // borrowed data that the comment deletes in the end
};

struct CommentBlock {
    void *Data;
    unsigned int Size;
    unsigned int Flags;
    unsigned int Offset;
    CommentBlock *Next;
};

class CShaderComment {
public:
    CShaderComment(unsigned int tag);                                               // 0x6b4253
    ~CShaderComment();                                                              // 0x6b426b
    int Add(const void *data, unsigned int size, unsigned int flags,
        unsigned int *offset);                                                      // 0x6b42a1
    unsigned int GetWordCount();                                                    // 0x6b43d8
    int Write(unsigned int *code, unsigned int count);                              // 0x6b43e4

    unsigned int Tag;
    unsigned int Size;
    CommentBlock *First;
    CommentBlock **Last;
};

// What the table of constants says of a type.
struct ShaderTypeInfo {
    unsigned short Class;
    unsigned short Type;
    unsigned short Rows;
    unsigned short Columns;
    unsigned short Elements;
    unsigned short MemberCount;
    unsigned int Members;
};
struct ShaderMemberInfo {
    unsigned int Name;
    unsigned int Type;
};

// What the table of constants says of a variable.
struct ShaderConstantInfo {
    unsigned int Name;
    unsigned short RegisterSet;
    unsigned short RegisterIndex;
    unsigned short RegisterCount;
    unsigned short Flags;
    unsigned int Type;
    unsigned int Default;
};

int GetRegisterSize(CNode *type, unsigned int *count, unsigned int *components);    // 0x6b44e1
int AddDefault(CShaderComment *comment, unsigned int count, unsigned int components, CNode *value,
    unsigned int *offset);                                                          // 0x6b468f
unsigned int CountNumbers(CNode *type);                                             // 0x6e5d33
int AddTypeInfo(CShaderComment *comment, CNode *type, unsigned int count,
    unsigned int *offset);                                                          // 0x6e5d91

#endif // CAMPAIGN_LIB_D3DX_SHADER_COMMENT_H
