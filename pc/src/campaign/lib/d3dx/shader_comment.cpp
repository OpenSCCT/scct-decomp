// shader_comment.cpp -- builds a comment instruction of a shader, and what the table of constants
// in it needs to know of a variable
//
// Every name of a class, a member or a method is invented: the library keeps none.
#include <ctype.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

#include "buffer.h"
#include "shader_comment.h"

// Constructs an empty comment that starts with a tag. Invented name.
CShaderComment::CShaderComment(unsigned int tag)
{
    Tag = tag;
    Size = 0;
    First = NULL;
    Last = &First;
}

// Deletes the blocks, and the data that the comment owns. Invented name.
CShaderComment::~CShaderComment()
{
    while (First) {
        CommentBlock *block = First;
        First = block->Next;
        if ((block->Flags & COMMENT_OWNED) || !(block->Flags & COMMENT_BORROWED)) {
            delete[] (char *)block->Data;
        }
        delete block;
    }
}

// Adds data and says where it will stand. A size of -1 stands for a string. Data that is in the
// comment already is used again. Invented name.
int CShaderComment::Add(const void *data, unsigned int size, unsigned int flags,
    unsigned int *offset)
{
    if (size && !data) {
        return E_FAIL;
    }
    if (size == -1) {
        size = strlen((const char *)data) + 1;
    }
    if (!(flags & COMMENT_BORROWED)) {
        flags |= COMMENT_SHARED;
    }
    CommentBlock *block;
    if (flags & COMMENT_SHARED) {
        for (block = First; block; block = block->Next) {
            if ((block->Flags & COMMENT_SHARED) && size == block->Size
                && !memcmp(data, block->Data, size)) {
                if (offset) {
                    *offset = block->Offset;
                }
                if ((flags & COMMENT_BORROWED) && (flags & COMMENT_OWNED)) {
                    delete[] (char *)data;
                }
                return S_OK;
            }
        }
    }
    block = new CommentBlock;
    if (!block) {
        return E_OUTOFMEMORY;
    }
    if (!(flags & COMMENT_BORROWED)) {
        block->Data = new char[size];
        if (!block->Data) {
            delete block;
            return E_OUTOFMEMORY;
        }
        memcpy(block->Data, data, size);
    } else {
        block->Data = (void *)data;
    }
    if (!(flags & COMMENT_PACKED)) {
        Size = (Size + 3) & ~3;
    }
    block->Offset = Size;
    block->Flags = flags;
    block->Size = size;
    block->Next = NULL;
    Size += size;
    *Last = block;
    Last = &block->Next;
    if (offset) {
        *offset = block->Offset;
    }
    return S_OK;
}

// Returns how many words of the code the comment takes: its instruction, its tag and its data.
// Invented name.
unsigned int CShaderComment::GetWordCount()
{
    return (Size + 3) / 4 + 2;
}

// Writes the comment as an instruction of a number of words; -1 stands for as many as it needs.
// Invented name.
int CShaderComment::Write(unsigned int *code, unsigned int count)
{
    if (count == -1) {
        count = (Size + 3) / 4 + 2;
    } else if (count < (Size + 3) / 4 + 2) {
        return E_FAIL;
    }
    if (count > 0x8000) {
        return E_FAIL;
    }
    code[0] = (((count - 1) & 0x7fff) << 16) | 0xfffe;
    code[1] = Tag;
    char *out = (char *)(code + 2);
    unsigned int position = 0;
    for (CommentBlock *block = First; block; block = block->Next) {
        if (!(block->Flags & COMMENT_PACKED)) {
            unsigned int padding = ((position + 3) & ~3) - position;
            memset(out, 0xab, padding);
            out += padding;
            position += padding;
        }
        memcpy(out, block->Data, block->Size);
        out += block->Size;
        position += block->Size;
    }
    memset(out, 0xab, count * 4 - 8 - position);
    return S_OK;
}

// Constructs the search for the names of an asm block. Invented name.
CShaderNameLookup::CShaderNameLookup(CShaderParser *parser, CNodeScope *scope)
{
    Parser = parser;
    Scope = scope;
}

// Says how many registers a type takes, and how many components it uses of each. Invented name.
int GetRegisterSize(CNode *type, unsigned int *count, unsigned int *components)
{
    unsigned int unused;
    if (!components) {
        components = &unused;
    }
    if (type->Kind == NODE_TYPE) {
        if (((CNodeType *)type)->Class == CLASS_VECTOR
            || ((CNodeType *)type)->Class == CLASS_SCALAR) {
            *count = 1;
            *components = ((CNodeType *)type)->Columns;
        } else if (((CNodeType *)type)->Class == CLASS_MATRIX) {
            *count = ((CNodeType *)type)->Columns;
            *components = ((CNodeType *)type)->Rows;
        } else {
            return E_FAIL;
        }
    } else if (type->Kind == NODE_ARRAY) {
        int result = GetRegisterSize(((CNodeArray *)type)->Type, count, components);
        if (FAILED(result)) {
            return result;
        }
        *count = ((CNodeArray *)type)->Count * *count;
    } else if (type->Kind == NODE_LIST) {
        *count = 0;
        *components = 0;
        do {
            unsigned int memberCount;
            unsigned int memberComponents;
            CNodeVariable *member = (CNodeVariable *)((CNodeDeclaration *)type->Value)->Type;
            int result = GetRegisterSize(member->Type, &memberCount, &memberComponents);
            if (FAILED(result)) {
                return result;
            }
            *count += memberCount;
            *components = memberComponents > *components ? memberComponents : *components;
        } while (NULL != (type = type->Next));
    } else {
        return E_FAIL;
    }
    return S_OK;
}

// Finds the variable that a constant register of an asm block stands for, and says how many
// registers it takes. Invented name.
int CShaderNameLookup::FindConstant(const ShaderToken *token, const char *name,
    unsigned int *count)
{
    ShaderToken constant = *token;
    constant.Type = TOKEN_STRING;
    constant.Name = name + 2;
    CNodeVariable *variable;
    if (Parser->LookUp(1, &constant, NULL, NULL, Scope, 2, (CNode **)&variable, NULL)) {
        *count = 0;
        return S_OK;
    }
    int result = GetRegisterSize(variable->Type, count, NULL);
    if (FAILED(result)) {
        return result;
    }
    if (memcmp(name, "b_", 2) == 0) {
        if (*count != 1 || variable->Type->Kind != NODE_TYPE
            || ((CNodeType *)variable->Type)->Class != CLASS_SCALAR
            || ((CNodeType *)variable->Type)->Base != BASE_BOOL) {
            Parser->Tokenizer->Errors.Error(token, 0xb54, "boolean constant register '%s' must be "
                "defined as a variable of type bool only", name);
            return E_FAIL;
        }
    } else if (memcmp(name, "i_", 2) == 0) {
        if (*count != 1 || variable->Type->Kind != NODE_TYPE
            || ((CNodeType *)variable->Type)->Class != CLASS_VECTOR
            || ((CNodeType *)variable->Type)->Base != BASE_INTEGER_32
            || ((CNodeType *)variable->Type)->Columns < 3) {
            Parser->Tokenizer->Errors.Error(token, 0xb55, "integer constant register '%s' must be "
                "defined as a variable of type int3 or int4 only", name);
            return E_FAIL;
        }
    }
    return S_OK;
}

// Adds the numbers that a variable starts with, four to a register. Invented name.
int AddDefault(CShaderComment *comment, unsigned int count, unsigned int components, CNode *value,
    unsigned int *offset)
{
    int result = S_OK;
    float *numbers = NULL;
    CNode *values;
    if (value->Kind == NODE_EXPRESSION) {
        values = ((CNodeExpression *)value)->Left;
    }
    if (values->Kind == NODE_LIST) {
        unsigned int size = count * 4 * sizeof(float);
        numbers = (float *)new char[size];
        if (!numbers) {
            result = E_OUTOFMEMORY;
        } else {
            memset(numbers, 0, size);
            for (unsigned int i = 0; i < count; i++) {
                for (unsigned int j = 0; j < components; j++) {
                    CNodeValue *constant = (CNodeValue *)values->Value;
                    int type = constant->Constant.Type;
                    if (type == VALUE_FLOAT) {
                        numbers[i * 4 + j] = (float)constant->Constant.Float;
                    } else if (type == VALUE_INTEGER) {
                        ((int *)numbers)[i * 4 + j] = constant->Constant.Integer;
                    } else {
                        ((int *)numbers)[i * 4 + j] = constant->Constant.Integer;
                    }
                    values = values->Next;
                }
            }
            result = comment->Add(numbers, size, COMMENT_SHARED | COMMENT_PACKED, offset);
        }
    }
    delete[] (char *)numbers;
    return result;
}
