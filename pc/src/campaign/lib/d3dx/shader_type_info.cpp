// shader_type_info.cpp -- describes the types of a shader in its table of constants
//
// Every name is invented: the library keeps none.
#include <stddef.h>
#include <string.h>

#include "buffer.h"
#include "shader_comment.h"

// Says how many numbers a type holds. Invented name.
unsigned int CountNumbers(CNode *type)
{
    if (!type) {
        return 0;
    }
    switch (type->Kind) {
    case NODE_LIST:
        return CountNumbers(type->Next) + CountNumbers(type->Value);
    case NODE_ARRAY:
        return CountNumbers(((CNodeArray *)type)->Type) * ((CNodeArray *)type)->Count;
    case NODE_TYPE:
        return ((CNodeType *)type)->Rows * ((CNodeType *)type)->Columns;
    case NODE_DECLARATION:
        return CountNumbers(((CNodeDeclaration *)type)->Type);
    case NODE_VARIABLE:
        return CountNumbers(((CNodeVariable *)type)->Type);
    default:
        return 0;
    }
}

// Adds the description of a type, or of an array with that many elements. Invented name.
int AddTypeInfo(CShaderComment *comment, CNode *type, unsigned int count, unsigned int *offset)
{
    ShaderTypeInfo info;
    int result;
    for (;;) {
        if (!offset) {
            return S_OK;
        }
        switch (type->Kind) {
        case NODE_ARRAY:
            count *= ((CNodeArray *)type)->Count;
            type = ((CNodeArray *)type)->Type;
            continue;
        case NODE_TYPE:
            memset(&info, 0, sizeof(info));
            switch (((CNodeType *)type)->Class) {
            case CLASS_SCALAR:
                info.Class = 0;
                break;
            case CLASS_VECTOR:
                info.Class = 1;
                break;
            case CLASS_MATRIX:
                info.Class = ((CNodeType *)type)->Flags & TYPE_ROW_MAJOR ? 2 : 3;
                break;
            case CLASS_OBJECT:
                info.Class = 4;
                break;
            }
            switch (((CNodeType *)type)->Base) {
            case BASE_BOOL:
                info.Type = 1;
                break;
            case BASE_INTEGER_LITERAL:
            case BASE_INTEGER_8:
            case BASE_INTEGER_16:
            case BASE_INTEGER_32:
            case BASE_UNSIGNED_LITERAL:
            case BASE_UNSIGNED_8:
            case BASE_UNSIGNED_16:
            case BASE_UNSIGNED_32:
                info.Type = 2;
                break;
            case BASE_FLOAT_LITERAL:
            case BASE_HALF:
            case BASE_FLOAT:
            case BASE_DOUBLE:
                info.Type = 3;
                break;
            case BASE_NULL:
                info.Type = 2;
                break;
            case BASE_STRING:
                info.Type = 4;
                break;
            case BASE_TEXTURE:
                info.Type = 5;
                break;
            case BASE_TEXTURE_1D:
                info.Type = 6;
                break;
            case BASE_TEXTURE_2D:
                info.Type = 7;
                break;
            case BASE_TEXTURE_3D:
                info.Type = 8;
                break;
            case BASE_TEXTURE_CUBE:
                info.Type = 9;
                break;
            case BASE_SAMPLER:
                info.Type = 10;
                break;
            case BASE_SAMPLER_1D:
                info.Type = 11;
                break;
            case BASE_SAMPLER_2D:
                info.Type = 12;
                break;
            case BASE_SAMPLER_3D:
                info.Type = 13;
                break;
            case BASE_SAMPLER_CUBE:
                info.Type = 14;
                break;
            case BASE_PIXEL_SHADER:
                info.Type = 15;
                break;
            case BASE_VERTEX_SHADER:
                info.Type = 16;
                break;
            case BASE_PIXEL_FRAGMENT:
                info.Type = 17;
                break;
            case BASE_VERTEX_FRAGMENT:
                info.Type = 18;
                break;
            default:
                info.Type = 0;
                break;
            }
            info.Rows = (unsigned short)((CNodeType *)type)->Rows;
            info.Columns = (unsigned short)((CNodeType *)type)->Columns;
            info.Elements = (unsigned short)count;
            result = comment->Add(&info, sizeof(info), COMMENT_SHARED, offset);
            if (FAILED(result)) {
                return result;
            }
            return S_OK;
        case NODE_LIST: {
            memset(&info, 0, sizeof(info));
            info.Class = 5;
            info.Type = 0;
            info.Rows = 1;
            info.Columns = (unsigned short)CountNumbers(type);
            info.Elements = (unsigned short)count;
            for (CNode *node = type; node; node = node->Next) {
                info.MemberCount++;
            }
            ShaderMemberInfo *members = new ShaderMemberInfo[info.MemberCount];
            if (!members) {
                return E_OUTOFMEMORY;
            }
            ShaderMemberInfo *member = members;
            do {
                CNodeDeclaration *declaration = (CNodeDeclaration *)type->Value;
                CNodeVariable *variable = (CNodeVariable *)declaration->Type;
                const char *name = ((CNodeToken *)declaration->Name)->Token.Name;
                result = comment->Add(name, 0xffffffff,
                    COMMENT_BORROWED | COMMENT_SHARED | COMMENT_PACKED, &member->Name);
                if (FAILED(result)) {
                    delete[] members;
                    return result;
                }
                result = AddTypeInfo(comment, variable->Type, 1, &member->Type);
                if (FAILED(result)) {
                    delete[] members;
                    return result;
                }
                type = type->Next;
                member++;
            } while (type);
            result = comment->Add(members, info.MemberCount * sizeof(ShaderMemberInfo),
                COMMENT_SHARED, &info.Members);
            delete[] members;
            if (FAILED(result)) {
                return result;
            }
            result = comment->Add(&info, sizeof(info), COMMENT_SHARED, offset);
            if (FAILED(result)) {
                return result;
            }
            return S_OK;
        }
        default:
            return E_FAIL;
        }
    }
}
