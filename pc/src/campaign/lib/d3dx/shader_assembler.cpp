// shader_assembler.cpp -- turns the text of a shader in assembly language into its tokens
//
// Every name of a class, a member or a function is invented: the library keeps none.
#include <ctype.h>
#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../../core/windows_api.h"
#include "assembler_grammar.h"
#include "buffer.h"
#include "d3dx_error.h"
#include "shader_assembler.h"
#include "shader_comment.h"
#include "shader_program.h"
#include "shader_target.h"

extern "C" {
__declspec(dllimport) HMODULE __stdcall GetModuleHandleA(LPCSTR name);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(LPCSTR name);
__declspec(dllimport) void *__stdcall GetProcAddress(HMODULE module, LPCSTR name);
}

HRESULT D3DXCreateBuffer(unsigned long size, ID3DXBuffer **buffer);                 // 0x697933

// The word of a register that an instruction reads.
#define SOURCE_WORD(source) (0x80000000 | (((source)->RegisterType << 28) & 0x70000000) \
    | (((source)->RegisterType << 8) & 0x1800) | ((source)->Modifier & 0xf000000) \
    | ((source)->Index & 0x7ff) | ((source)->Swizzle & 0xff0000))

// Takes a name such as "TEXCOORD3" apart. Invented name.
int ParseSemantic(const char *name, unsigned char *semantic, unsigned char *index)
{
    char letters[24];
    unsigned char number;
    const char *end = name;
    while (*end && isalpha(*end)) {
        end++;
    }
    if (*end) {
        number = atoi(end);
    } else {
        number = 0;
    }
    if (number > 15) {
        *semantic = 0;
        *index = 0xff;
        return E_FAIL;
    }
    unsigned int length = end - name;
    if (length == 0 || length > 20) {
        return E_FAIL;
    }
    while (*end && isdigit(*end)) {
        end++;
    }
    if (*end) {
        return E_FAIL;
    }
    for (end = name; *end && isalpha(*end); end++) {
        letters[end - name] = toupper(*end);
    }
    unsigned char kind;
    if (!strncmp(letters, "POSITION", length)) {
        kind = SEMANTIC_POSITION;
    } else if (!strncmp(letters, "BLENDWEIGHT", length)) {
        kind = SEMANTIC_BLENDWEIGHT;
    } else if (!strncmp(letters, "BLENDINDICES", length)) {
        kind = SEMANTIC_BLENDINDICES;
    } else if (!strncmp(letters, "NORMAL", length)) {
        kind = SEMANTIC_NORMAL;
    } else if (!strncmp(letters, "PSIZE", length)) {
        kind = SEMANTIC_PSIZE;
    } else if (!strncmp(letters, "TEXCOORD", length)) {
        kind = SEMANTIC_TEXCOORD;
    } else if (!strncmp(letters, "TANGENT", length)) {
        kind = SEMANTIC_TANGENT;
    } else if (!strncmp(letters, "BINORMAL", length)) {
        kind = SEMANTIC_BINORMAL;
    } else if (!strncmp(letters, "TESSFACTOR", length)) {
        kind = SEMANTIC_TESSFACTOR;
    } else if (!strncmp(letters, "POSITIONT ", length)) {
        kind = SEMANTIC_POSITIONT;
    } else if (!strncmp(letters, "COLOR", length)) {
        kind = SEMANTIC_COLOR;
    } else if (!strncmp(letters, "FOG", length)) {
        kind = SEMANTIC_FOG;
    } else if (!strncmp(letters, "DEPTH", length)) {
        kind = SEMANTIC_DEPTH;
    } else if (!strncmp(letters, "SAMPLE", length)) {
        kind = SEMANTIC_SAMPLE;
    } else if (!strncmp(letters, "DIFFUSE", length)) {
        number = 0;
        kind = SEMANTIC_COLOR;
    } else if (!strncmp(letters, "SPECULAR", length)) {
        number = 1;
        kind = SEMANTIC_COLOR;
    } else {
        return E_FAIL;
    }
    *semantic = kind;
    *index = number;
    return S_OK;
}

// Constructs an assembler without a shader. Invented name.
CShaderAssembler::CShaderAssembler()
{
    Errors = NULL;
    Tokenizer = NULL;
    Validator = NULL;
    Stack = NULL;
    Code = NULL;
    CodeCount = 0;
    CodeCapacity = 0;
    Registers = NULL;
}

// Reports an error. The parser calls it with "syntax error" for a token that fits nowhere.
// Invented name.
void SyntaxError(CShaderAssembler *assembler, const char *format, ...)
{
    char message[4096];
    assembler->bError = 1;
    if (!strcmp(format, "syntax error")) {
        assembler->Errors->Unexpected(2000, &assembler->Token);
        if (assembler->Token.Type == TOKEN_IDENTIFIER) {
            if (assembler->ErrorNumber == 2023) {
                assembler->Errors->Error(&assembler->Token, 2023,
                    "'%s' is not a valid instruction in this shader version",
                    assembler->Token.Name);
            }
            if (assembler->ErrorNumber == 2024) {
                assembler->Errors->Error(&assembler->Token, 2024,
                    "invalid instruction modifiers '%s'", assembler->Token.Name);
            }
        }
    } else {
        va_list arguments;
        va_start(arguments, format);
        _vsnprintf(message, sizeof(message), format, arguments);
        message[255] = 0;       // the buffer is longer than that
        assembler->Errors->Error(&assembler->Token, 0, "%s", message);
    }
}

// Passes a message of the validator on. Invented name.
int __stdcall ReportValidation(const char *file, unsigned int line, unsigned int kind,
    unsigned int number, const char *text, void *context)
{
    CShaderAssembler *assembler = (CShaderAssembler *)context;
    switch (kind & 0xffff) {
    case 2:
    case 6:
        assembler->Errors->Error(assembler->Place, number + 5000, "%s", text);
        assembler->bError = 1;
        break;
    case 1:
    case 5:
        assembler->Errors->Warning(assembler->Place, number + 5000, "%s", text);
        break;
    }
    return 0;
}

// Reports that a node of the grammar could not be made. Invented name.
CNode *CShaderAssembler::CheckProduction(CNode *node)
{
    if (!node) {
        if (!bError) {
            Errors->Error(&Token, 0, "internal error: production failed");
            bError = 1;
        }
        bFatal = 1;
        return NULL;
    }
    return node;
}

// Reads the components that an instruction writes. Invented name.
unsigned int CShaderAssembler::ReadMask(const ShaderToken *token)
{
    unsigned int mask = 0;
    const char *text = token->Name;
    if (text && *text) {
        unsigned int previous;
        for (const char *letter = text; *letter; letter++) {
            unsigned int component;
            switch (*letter) {
            case 'x':
            case 'r':
                component = 0;
                mask |= 0x10000;
                break;
            case 'y':
            case 'g':
                component = 1;
                mask |= 0x20000;
                break;
            case 'z':
            case 'b':
                component = 2;
                mask |= 0x40000;
                break;
            case 'w':
            case 'a':
                component = 3;
                mask |= 0x80000;
                break;
            default:
                goto invalid;
            }
            if (letter != text && component <= previous) {
                goto invalid;
            }
            previous = component;
        }
        return mask;
invalid:
        Errors->Error(token, 2003, "invalid mask '%s'", text);
        bError = 1;
        return 0;
    }
    return 0xf0000;
}

// Reads the order of the components that an instruction reads. The last letter stands for all that
// follow. Invented name.
unsigned int CShaderAssembler::ReadSwizzle(const ShaderToken *token)
{
    const char *text = token->Name;
    unsigned int swizzle = 0;
    unsigned int component = 0;
    const char *letter = token->Name;
    if (text && *text) {
        for (unsigned int shift = 16; shift < 24; shift += 2) {
            if (*letter) {
                switch (*letter) {
                case 'x':
                case 'r':
                    component = 0;
                    break;
                case 'y':
                case 'g':
                    component = 1;
                    break;
                case 'z':
                case 'b':
                    component = 2;
                    break;
                case 'w':
                case 'a':
                    component = 3;
                    break;
                default:
                    goto invalid;
                }
                letter++;
            }
            swizzle |= component << shift;
        }
        if (*letter) {
invalid:
            Errors->Error(token, 2004, "invalid swizzle '%s'", text);
            bError = 1;
            return 0;
        }
        return swizzle;
    }
    return 0xe40000;
}

// Shows the validator the words that it has not seen. Invented name.
int CShaderAssembler::Validate(const ShaderToken *place)
{
    if (Validator && ValidCount < CodeCount) {
        Place = place;
        int result = Validator->Instruction(place->File, place->Line, &Code[ValidCount],
            CodeCount - ValidCount);
        if (FAILED(result)) {
            bError = 1;
            bFatal = 1;
        }
        ValidCount = CodeCount;
        return result;
    }
    return S_OK;
}

// Makes room for more words. Invented name.
int CShaderAssembler::Reserve(unsigned int count)
{
    if (CodeCount + count > CodeCapacity) {
        unsigned int capacity = CodeCapacity;
        if (capacity == 0) {
            capacity = 256;
        }
        while (CodeCount + count > capacity) {
            capacity *= 2;
        }
        unsigned int *code = new unsigned int[capacity];
        if (!code) {
            return E_OUTOFMEMORY;
        }
        memcpy(code, Code, CodeCount * sizeof(unsigned int));
        delete Code;
        Code = code;
        CodeCapacity = capacity;
    }
    return S_OK;
}

// Adds one word. Invented name.
int CShaderAssembler::WriteWord(unsigned int word)
{
    int result = Reserve(1);
    if (FAILED(result)) {
        return result;
    }
    Code[CodeCount++] = word;
    return S_OK;
}

// Writes an instruction with its registers. Invented name.
int CShaderAssembler::WriteInstruction(CNodeCode *instruction)
{
    instruction->Offset = CodeCount * sizeof(unsigned int);
    unsigned int size = 1;
    int bRelocated = 0;
    if (instruction->Opcode == OPCODE_DCL) {
        size = 2;
    }
    if (Registers) {
        if (instruction->Opcode == OPCODE_CALLNZ || instruction->Opcode == OPCODE_CALL
            || instruction->Opcode == OPCODE_RET || instruction->Opcode == OPCODE_LABEL) {
            Errors->Error(&instruction->Token, 2025,
                "call, callnz, label, and ret instructions are not allowed in assembly fragments");
            return E_FAIL;
        }
        if (instruction->Opcode == OPCODE_M4X4 || instruction->Opcode == OPCODE_M4X3
            || instruction->Opcode == OPCODE_M3X4 || instruction->Opcode == OPCODE_M3X3
            || instruction->Opcode == OPCODE_M3X2) {
            CNodeRegister *matrix = (CNodeRegister *)instruction->Sources[1];
            if (matrix && matrix->RegisterType == REGISTER_TEMPORARY) {
                Errors->Error(&instruction->Token, 2026,
                    "Matrices cannot be specified in temp registers with the fragment linker");
                return E_FAIL;
            }
        }
    }

    CNodeRegister *destination = (CNodeRegister *)instruction->Destination;
    if (destination && destination->Kind == NODE_REGISTER) {
        size++;
        if (destination->RegisterType == -1) {
            bRelocated = 1;
        }
        if (destination->Modifier) {
            Errors->Error(&instruction->Token, 2014,
                "source modifiers are not allowed on destination parameters");
            bError = 1;
        }
        CNodeRegister *relative = (CNodeRegister *)destination->Relative;
        if (relative) {
            if (Model >= MODEL_VS_3_0 && Model <= MODEL_VS_3_SW) {
                if (relative->RegisterType == -1) {
                    bRelocated = 1;
                }
                if (relative->Relative) {
                    Errors->Error(&instruction->Token, 2009, "only one address register reference "
                        "is allowed in a relative address expression");
                    bError = 1;
                }
                size++;
            } else {
                Errors->Error(&instruction->Token, 2008, "relative addressing of destination "
                    "parameters is not supported in this shader version");
                bError = 1;
            }
        }
    }
    if (instruction->Predicate && instruction->Predicate->Kind == NODE_REGISTER) {
        if ((Model >= MODEL_VS_1_1 && Model <= MODEL_VS_2_0)
            || (Model >= MODEL_PS_1_1 && Model <= MODEL_PS_2_0)) {
            Errors->Error(&instruction->Token, 2021,
                "predicates are not supported in this shader version");
            bError = 1;
        }
        CNodeRegister *predicate = (CNodeRegister *)instruction->Predicate;
        size++;
        if (predicate->RegisterType == -1) {
            bRelocated = 1;
        }
        if (predicate->Modifier && predicate->Modifier != MODIFIER_NOT) {
            Errors->Error(&instruction->Token, 2019,
                "source modifiers are not allowed on predicates");
            bError = 1;
        }
        if (predicate->Relative) {
            Errors->Error(&instruction->Token, 2020,
                "relative addressing of predicates is not supported in this shader version");
            bError = 1;
        }
    }
    unsigned int i;
    for (i = 0; i < 4; i++) {
        CNodeRegister *source = (CNodeRegister *)instruction->Sources[i];
        if (!source) {
            break;
        }
        size++;
        if (instruction->Opcode != OPCODE_DEF && instruction->Opcode != OPCODE_DEFI
            && instruction->Opcode != OPCODE_DEFB) {
            if (source->RegisterType == -1) {
                bRelocated = 1;
            }
            CNodeRegister *relative = (CNodeRegister *)source->Relative;
            if (relative) {
                if (relative->RegisterType == -1) {
                    bRelocated = 1;
                }
                if (relative->Relative) {
                    Errors->Error(&instruction->Token, 2009, "only one address register reference "
                        "is allowed in a relative address expression");
                    bError = 1;
                }
                if (Model != MODEL_VS_1_1) {
                    size++;
                }
            }
        }
    }

    int result = Reserve(size);
    if (FAILED(result)) {
        return result;
    }
    unsigned int end = CodeCount + size;
    unsigned int word = instruction->Opcode;
    if (word == OPCODE_SUB && ((Model >= MODEL_VS_1_1 && Model <= MODEL_VS_3_SW)
        || (Model >= MODEL_PS_2_0 && Model <= MODEL_PS_3_SW))) {
        CNodeRegister *source = (CNodeRegister *)instruction->Sources[1];
        word = OPCODE_ADD;
        switch (source->Modifier) {
        case MODIFIER_NONE:
            source->Modifier = MODIFIER_NEGATE;
            break;
        case MODIFIER_NEGATE:
            source->Modifier = MODIFIER_NONE;
            break;
        case MODIFIER_BIAS:
            source->Modifier = MODIFIER_NEGATE_BIAS;
            break;
        case MODIFIER_NEGATE_BIAS:
            source->Modifier = MODIFIER_BIAS;
            break;
        case MODIFIER_SIGN:
            source->Modifier = MODIFIER_NEGATE_SIGN;
            break;
        case MODIFIER_NEGATE_SIGN:
            source->Modifier = MODIFIER_SIGN;
            break;
        case MODIFIER_DOUBLE:
            source->Modifier = MODIFIER_NEGATE_DOUBLE;
            break;
        case MODIFIER_NEGATE_DOUBLE:
            source->Modifier = MODIFIER_DOUBLE;
            break;
        case MODIFIER_ABSOLUTE:
            source->Modifier = MODIFIER_NEGATE_ABSOLUTE;
            break;
        case MODIFIER_NEGATE_ABSOLUTE:
            source->Modifier = MODIFIER_ABSOLUTE;
            break;
        case MODIFIER_COMPLEMENT:
        case MODIFIER_DIVIDE_Z:
        case MODIFIER_DIVIDE_W:
        case MODIFIER_NOT:
            Errors->Error(&instruction->Token, 2013,
                "source modifiers incompatible with SUB instruction");
            bError = 1;
            break;
        }
    }
    if (instruction->bCoissue) {
        word |= 0x40000000;
    }
    if (instruction->Predicate) {
        word |= 0x10000000;
    }
    if ((Model >= MODEL_VS_2_0 && Model <= MODEL_VS_3_SW)
        || (Model >= MODEL_PS_2_0 && Model <= MODEL_PS_3_SW)) {
        word |= (size - 1) << 24;
    }
    if (instruction->Opcode == OPCODE_IFC || instruction->Opcode == OPCODE_BREAKC
        || instruction->Opcode == OPCODE_SETP) {
        word |= (instruction->Controls & 7) << 16;
    }
    Code[CodeCount++] = word;
    if (instruction->Opcode == OPCODE_DCL) {
        Code[CodeCount++] = instruction->Controls | 0x80000000;
    }

    destination = (CNodeRegister *)instruction->Destination;
    if (destination && destination->Kind == NODE_REGISTER) {
        if (Model == MODEL_VS_1_1 && destination->WriteMask == 0xf0000) {
            if (instruction->Opcode == OPCODE_M4X3 || instruction->Opcode == OPCODE_M3X3) {
                destination->WriteMask = 0x70000;
            } else if (instruction->Opcode == OPCODE_M3X2) {
                destination->WriteMask = 0x30000;
            }
        }
        word = 0x80000000 | ((destination->RegisterType << 28) & 0x70000000)
            | ((destination->RegisterType << 8) & 0x1800) | (instruction->Modifiers & 0xff00000)
            | (destination->Index & 0x7ff) | (destination->WriteMask & 0xf0000);
        if (destination->Relative) {
            word |= 0x2000;
        }
        Code[CodeCount++] = word;
        CNodeRegister *relative = (CNodeRegister *)destination->Relative;
        if (relative) {
            Code[CodeCount++] = SOURCE_WORD(relative);
        }
    }
    if (instruction->Predicate && instruction->Predicate->Kind == NODE_REGISTER) {
        CNodeRegister *predicate = (CNodeRegister *)instruction->Predicate;
        Code[CodeCount++] = SOURCE_WORD(predicate);
    }
    if (instruction->Opcode == OPCODE_DEF) {
        float value;
        for (i = 0; i < 4; i++) {
            CNodeToken *number = (CNodeToken *)instruction->Sources[i];
            if (!number) {
                break;
            }
            switch (number->Token.Type) {
            case TOKEN_HALF:
            case TOKEN_FLOAT:
            case TOKEN_DOUBLE:
            case TOKEN_FLOAT_LITERAL:
                value = (float)number->Token.Float;
                Code[CodeCount] = *(unsigned int *)&value;
                break;
            }
            CodeCount++;
        }
    } else if (instruction->Opcode == OPCODE_DEFI) {
        for (i = 0; i < 4; i++) {
            CNodeToken *number = (CNodeToken *)instruction->Sources[i];
            if (!number) {
                break;
            }
            switch (number->Token.Type) {
            case TOKEN_INTEGER:
            case TOKEN_BOOLEAN:
                Code[CodeCount] = number->Token.Integer;
                break;
            }
            CodeCount++;
        }
    } else if (instruction->Opcode == OPCODE_DEFB) {
        CNodeToken *number = (CNodeToken *)instruction->Sources[0];
        Code[CodeCount++] = number->Token.Integer != 0;
    } else {
        for (i = 0; i < 4; i++) {
            CNodeRegister *source = (CNodeRegister *)instruction->Sources[i];
            if (!source) {
                break;
            }
            if (Model == MODEL_VS_1_1 && source->Swizzle == 0xe40000
                && (instruction->Opcode == OPCODE_RCP || instruction->Opcode == OPCODE_RSQ
                    || instruction->Opcode == OPCODE_EXP || instruction->Opcode == OPCODE_EXPP
                    || instruction->Opcode == OPCODE_LOG || instruction->Opcode == OPCODE_LOGP)) {
                source->Swizzle = 0xff0000;
            }
            word = SOURCE_WORD(source);
            if (source->Relative) {
                word |= 0x2000;
            }
            Code[CodeCount++] = word;
            CNodeRegister *relative = (CNodeRegister *)source->Relative;
            if (relative) {
                if (Model == MODEL_VS_1_1) {
                    if (relative->RegisterType != REGISTER_TEXTURE || relative->Modifier
                        || relative->Index || relative->Swizzle) {
                        Errors->Error(&instruction->Token, 2007,
                            "only a0.x is allowed as a relative address register in vs_1_1");
                        bError = 1;
                    }
                } else {
                    Code[CodeCount++] = SOURCE_WORD(relative);
                }
            }
        }
    }
    if (CodeCount != end) {
        Errors->Error(&instruction->Token, 0, "internal error: instruction size mismatch");
        bError = 1;
    }
    if (bRelocated) {
        ValidCount = CodeCount;
    } else if (FAILED(Validate(&instruction->Token))) {
        bFatal = 1;
    }
    return S_OK;
}

// Orders register names: first by what follows the prefix, then by the prefix. Invented name.
int __cdecl CompareEntries(const void *first, const void *second)
{
    const NameEntry *left = *(const NameEntry *const *)first;
    const NameEntry *right = *(const NameEntry *const *)second;
    if (memcmp("v_", left->Name, 2) && memcmp("r_", left->Name, 2)
        && memcmp("v_", right->Name, 2) && memcmp("r_", right->Name, 2)) {
        int result = strcmp(left->Name + 2, right->Name + 2);
        if (result == 0) {
            result = memcmp(left->Name, right->Name, 2);
        }
        return result;
    }
    return strcmp(left->Name, right->Name);
}

// Writes the names of the registers of a fragment into a comment in front of the code. Invented
// name.
int CShaderAssembler::WriteFragmentInfo()
{
    int result = S_OK;
    CShaderComment comment(0x464e4946);
    NameEntry **entries = NULL;
    ShaderConstantInfo *constants = NULL;
    unsigned int total = Registers->ConstantCount + Registers->TemporaryCount
        + Registers->InputCount;
    if (total) {
        entries = new NameEntry *[total];
        if (!entries) {
            result = E_OUTOFMEMORY;
            goto done;
        }
        unsigned int count = 0;
        Registers->Constants.GetEntries(entries);
        count = Registers->ConstantCount;
        Registers->Inputs.GetEntries(entries + count);
        count += Registers->InputCount;
        Registers->Temporaries.GetEntries(entries + count);
        count += Registers->TemporaryCount;
        qsort(entries, count, sizeof(NameEntry *), CompareEntries);

        unsigned int size = count * sizeof(ShaderConstantInfo);
        constants = (ShaderConstantInfo *)new char[size];
        if (!constants) {
            result = E_OUTOFMEMORY;
            goto done;
        }
        FragmentInfo info;
        memset(&info, 0, sizeof(info));
        info.Size = sizeof(info);
        info.unk_8 = 0;
        info.ConstantCount = count;
        result = comment.Add(&info, sizeof(info), COMMENT_BORROWED, NULL);
        if (FAILED(result)) {
            goto done;
        }
        memset(constants, 0, size);
        result = comment.Add(constants, size, COMMENT_BORROWED, &info.Constants);
        if (FAILED(result)) {
            goto done;
        }
        for (unsigned int i = 0; i < count; i++) {
            result = Lookup->AddConstant(&comment, &constants[i], entries[i]->Name,
                entries[i]->Register, Code[0]);
            if (FAILED(result)) {
                goto done;
            }
        }
        result = comment.Add(AssemblerName, -1, COMMENT_BORROWED | COMMENT_PACKED, &info.Creator);
        if (FAILED(result)) {
            goto done;
        }
        unsigned int length = comment.GetWordCount();
        if (length <= 0x8000) {
            result = Reserve(length);
            if (FAILED(result)) {
                goto done;
            }
            memmove(Code + 1 + length, Code + 1, (CodeCount - 1) * sizeof(unsigned int));
            result = comment.Write(Code + 1, length);
            if (FAILED(result)) {
                goto done;
            }
            CodeCount += length;
            CommentCount += length;
            ValidCount = CodeCount;
            result = S_OK;
        } else {
            Errors->Error(&Token, 2031, "fragment info exceeds maximum comment size");
            result = E_FAIL;
        }
    }
done:
    delete entries;
    delete constants;
    return result;
}

// Copies the words into a buffer. Invented name.
int CShaderAssembler::CreateBuffer(ID3DXBuffer **buffer)
{
    ID3DXBuffer *code;
    int result = D3DXCreateBuffer(CodeCount * sizeof(unsigned int), &code);
    if (FAILED(result)) {
        return result;
    }
    memcpy(code->GetBufferPointer(), Code, code->GetBufferSize());
    *buffer = code;
    return S_OK;
}

// Constructs the registers of a fragment: none yet. Invented name.
CFragmentRegisters::CFragmentRegisters()
{
    NextConstant = 0;
    ConstantCount = 0;
    InputCount = 0;
    TemporaryCount = 0;
}

// Finds a register of a fragment by its name, or gives a new name its number. Invented name.
int CFragmentRegisters::FindRegister(CShaderErrors *errors, CShaderNameLookup *lookup,
    const ShaderToken *token, const char *name, CNodeRegister *relative, int *registerType,
    unsigned int *modifier, unsigned int *index)
{
    if (strlen(name) <= 2) {
        errors->Error(token, 2005, "invalid register, input, or constant name '%s'", name);
        return E_FAIL;
    }
    unsigned int count;
    *registerType = 0;
    *modifier = 0;
    *index = 0;
    if (!memcmp(name, "v_", 2)) {
        *registerType = 1;
        NameEntry *entry = Inputs.Find(name);
        if (entry) {
            *index = entry->Register;
        } else {
            unsigned char semantic;
            unsigned char semanticIndex;
            if (FAILED(ParseSemantic(name + 2, &semantic, &semanticIndex))) {
                errors->Error(token, 2005, "Invalid input register '%s' specified", name);
                return E_FAIL;
            }
            *index = InputCount;
            Inputs.Add(name, InputCount, 1);
            InputCount++;
        }
        if (relative) {
            errors->Error(token, 2005,
                "addressing operations are not allowed on input registers '%s'", name);
            return E_FAIL;
        }
    } else if (!memcmp(name, "r_", 2)) {
        *registerType = 0;
        NameEntry *entry = Temporaries.Find(name);
        if (entry) {
            *index = entry->Register;
        } else {
            *index = TemporaryCount;
            Temporaries.Add(name, TemporaryCount, 1);
            TemporaryCount++;
        }
        if (relative) {
            errors->Error(token, 2005,
                "addressing operations not allowed on temporary registers '%s'", name);
            return E_FAIL;
        }
    } else if (!memcmp(name, "c_", 2) || !memcmp(name, "b_", 2) || !memcmp(name, "i_", 2)) {
        if (!memcmp(name, "b_", 2)) {
            *registerType = 14;
        } else {
            *registerType = memcmp(name, "i_", 2) ? 2 : 7;
        }
        NameEntry *entry = Constants.Find(name);
        if (entry) {
            *index = entry->Register;
            count = entry->RegisterCount;
        } else {
            int result = lookup->FindConstant(token, name, &count);
            if (FAILED(result)) {
                return result;
            }
            if (count == 0) {
                errors->Error(token, 2005,
                    "constant register '%s' must be defined as a variable '%s'", name, name + 2);
                return E_FAIL;
            }
            *index = NextConstant;
            Constants.Add(name, NextConstant, count);
            NextConstant += count;
            ConstantCount++;
        }
        if (relative) {
            if (relative->Index > count) {
                errors->Error(token, 2005, "constant register address out of bounds on constant "
                    "'%s', size %d, offset %d", name, count, relative->Index);
                return E_FAIL;
            }
            *index += relative->Index;
        }
    } else {
        errors->Error(token, 2005, "'%s' is not a valid register name.  Registers must start with "
            "v_, r_, c_, b_, or i_ depending on the register type.", name);
        return E_FAIL;
    }
    return S_OK;
}

// Reads the next token and gives it its number in the grammar. Invented name.
int CShaderAssembler::NextSymbol()
{
    for (;;) {
        if (FAILED(Tokenizer->NextToken(&Token))) {
            bError = 1;
            bFatal = 1;
            return -1;
        }
        switch (Token.Type) {
        case TOKEN_VERSION:
            return ASSEMBLER_OTHER;
        case TOKEN_CHARACTER:
            if (!Token.Character[1]) {
                return Token.Character[0];
            }
            return ASSEMBLER_OTHER;
        case TOKEN_INTEGER:
        case TOKEN_UNSIGNED:
        case TOKEN_BOOLEAN:
            return ASSEMBLER_INTEGER;
        case TOKEN_HALF:
        case TOKEN_FLOAT:
        case TOKEN_DOUBLE:
        case TOKEN_FLOAT_LITERAL:
            return ASSEMBLER_FLOAT;
        case TOKEN_IDENTIFIER:
            if (!strcmp(Token.Name, "entrypoint")) {
                return ASSEMBLER_ENTRYPOINT;
            }
            if (!strcmp(Token.Name, "true")) {
                return ASSEMBLER_TRUE;
            }
            if (!strcmp(Token.Name, "false")) {
                return ASSEMBLER_FALSE;
            }
            if (Model != MODEL_UNKNOWN) {
                return ReadInstruction(&Token);
            }
            return ASSEMBLER_IDENTIFIER;
        case TOKEN_STRING:
            return ASSEMBLER_OTHER;
        case TOKEN_END_OF_LINE:
            continue;
        case TOKEN_END_OF_FILE:
            return -1;
        }
        return ASSEMBLER_OTHER;
    }
}

// Deletes what the assembler holds. Invented name.
CShaderAssembler::~CShaderAssembler()
{
    if (Validator) {
        Validator->Release();
        Validator = NULL;
    }
    delete Stack;
    delete Code;
    delete Registers;
}

// Carries out a rule of the grammar on the values of its symbols. Invented name.
void CShaderAssembler::Production(unsigned int rule, unsigned int count)
{
    if (bFatal) {
        return;
    }

    CNode *values[16];
    CNode *node = NULL;
    unsigned int i;
    for (i = count; i > 0;) {
        CNodeList *entry = Stack;
        i--;
        if (!entry) {
            Errors->Error(&Token, 0, "internal error: stack underflow");
            bError = 1;
            return;
        }
        values[i] = entry->Value;
        Stack = (CNodeList *)entry->Next;
        entry->Value = NULL;
        entry->Next = NULL;
        delete entry;
    }

    switch (rule) {
    case 0:
    case 6:
        node = NULL;
        break;
    case 1:
    case 2:
    case 4:
    case 5:
    case 10:
    case 23:
    case 25:
    case 29:
    case 35:
    case 41:
    case 42:
    case 47:
    case 48:
        node = values[0];
        values[0] = NULL;
        break;
    case 3:
        node = AppendNode(values[1], values[0]);
        values[0] = NULL;
        values[1] = NULL;
        break;
    case 7:
        if (!EntryPoint) {
            EntryPoint = ((CNodeToken *)values[0])->Token.Name;
        }
        node = NULL;
        break;
    case 8:
        node = values[0];
        values[0] = NULL;
        WriteInstruction((CNodeCode *)node);
        break;
    case 9:
        node = values[0];
        values[0] = NULL;
        if (Model >= MODEL_PS_1_1 && Model <= MODEL_PS_1_4) {
            ((CNodeCode *)node)->bCoissue = 1;
            WriteInstruction((CNodeCode *)node);
        } else {
            Errors->Error(&((CNodeCode *)node)->Token, 2027,
                "instruction coissue is not supported in this shader version");
            bError = 1;
        }
        break;
    case 11:
        node = values[1];
        values[1] = NULL;
        if ((Model >= MODEL_VS_2_X && Model <= MODEL_VS_3_SW)
            || (Model >= MODEL_PS_2_X && Model <= MODEL_PS_3_SW)) {
            ((CNodeCode *)node)->Predicate = values[0];
            values[0] = NULL;
        } else {
            Errors->Error(&((CNodeCode *)node)->Token, 2028,
                "instruction predication is not supported in this shader version");
            bError = 1;
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
        node = values[0];
        values[0] = NULL;
        if (count > 1) {
            ((CNodeCode *)node)->Destination = values[1];
            values[1] = NULL;
        }
        for (i = 2; i < count; i++) {
            ((CNodeCode *)node)->Sources[i - 2] = values[i];
            values[i] = NULL;
        }
        break;
    case 21:
    case 22:
        node = values[0];
        values[0] = NULL;
        for (i = 1; i < count; i++) {
            ((CNodeCode *)node)->Sources[i - 1] = values[i];
            values[i] = NULL;
        }
        break;
    case 24:
        node = values[0];
        values[0] = NULL;
        if (((CNodeRegister *)node)->bScalar) {
            Errors->Error(&Token, 2022, "scalar registers cannot be masked");
            bError = 1;
            ((CNodeRegister *)node)->WriteMask = 0xf0000;
        } else {
            ((CNodeRegister *)node)->WriteMask = ReadMask(&((CNodeToken *)values[1])->Token);
        }
        break;
    case 26:
        node = values[0];
        values[0] = NULL;
        if (((CNodeRegister *)node)->Modifier) {
            Errors->Error(&Token, 2018, "not cannot be used with other modifiers");
            bError = 1;
        } else {
            ((CNodeRegister *)node)->Modifier = MODIFIER_NOT;
        }
        break;
    case 27:
        node = values[0];
        values[0] = NULL;
        switch (((CNodeRegister *)node)->Modifier) {
        case MODIFIER_NONE:
            ((CNodeRegister *)node)->Modifier = MODIFIER_NEGATE;
            break;
        case MODIFIER_BIAS:
            ((CNodeRegister *)node)->Modifier = MODIFIER_NEGATE_BIAS;
            break;
        case MODIFIER_SIGN:
            ((CNodeRegister *)node)->Modifier = MODIFIER_NEGATE_SIGN;
            break;
        case MODIFIER_DOUBLE:
            ((CNodeRegister *)node)->Modifier = MODIFIER_NEGATE_DOUBLE;
            break;
        case MODIFIER_DIVIDE_Z:
        case MODIFIER_DIVIDE_W:
            Errors->Error(&Token, 2011, "negate and divide modifiers cannot be combined");
            bError = 1;
            break;
        case MODIFIER_ABSOLUTE:
            ((CNodeRegister *)node)->Modifier = MODIFIER_NEGATE_ABSOLUTE;
            break;
        }
        break;
    case 28:
        node = values[1];
        values[1] = NULL;
        if (((CNodeToken *)values[0])->Token.Integer != 1) {
            Errors->Error(&Token, 2010, "invalid complement expression");
            bError = 1;
        } else if (Model < MODEL_PS_1_1 || Model > MODEL_PS_1_4) {
            Errors->Error(&Token, 2029, "complement is not supported in this shader version");
            bError = 1;
        } else if (((CNodeRegister *)node)->Modifier) {
            Errors->Error(&Token, 2012, "complement cannot be used with other modifiers");
            bError = 1;
        } else {
            ((CNodeRegister *)node)->Modifier = MODIFIER_COMPLEMENT;
        }
        break;
    case 30:
        node = values[0];
        values[0] = NULL;
        if (((CNodeRegister *)node)->bScalar) {
            Errors->Error(&Token, 2022, "scalar registers cannot be swizzled");
            bError = 1;
            ((CNodeRegister *)node)->Swizzle = 0xe40000;
        } else {
            ((CNodeRegister *)node)->Swizzle = ReadSwizzle(&((CNodeToken *)values[1])->Token);
        }
        break;
    case 33:
        node = ReadRegister(&((CNodeToken *)values[0])->Token, NULL);
        CheckProduction(node);
        break;
    case 34:
        node = ReadRegister(&((CNodeToken *)values[0])->Token, (CNodeRegister *)values[1]);
        CheckProduction(node);
        break;
    case 36: {
        CNodeRegister *other = (CNodeRegister *)values[1];
        node = values[0];
        values[0] = NULL;
        ((CNodeRegister *)node)->Index += other->Index;
        if (!((CNodeRegister *)node)->Relative) {
            ((CNodeRegister *)node)->Relative = other->Relative;
            other->Relative = NULL;
        } else if (other->Relative) {
            Errors->Error(&Token, 2009,
                "only one address register reference allowed in a relative address expression");
            bError = 1;
        }
        break;
    }
    case 37:
        node = new CNodeRegister(0, 0, 0, 0, values[0]);
        CheckProduction(node);
        values[0] = NULL;
        break;
    case 38:
        node = new CNodeRegister(0, 0, ((CNodeToken *)values[0])->Token.Integer, 0, NULL);
        CheckProduction(node);
        break;
    case 39:
        node = new CNodeToken(&Token);
        CheckProduction(node);
        ((CNodeToken *)node)->Token.Type = TOKEN_INTEGER;
        ((CNodeToken *)node)->Token.Integer = 1;
        break;
    case 40:
        node = new CNodeToken(&Token);
        CheckProduction(node);
        ((CNodeToken *)node)->Token.Type = TOKEN_INTEGER;
        ((CNodeToken *)node)->Token.Integer = 0;
        break;
    case 43:
        node = values[0];
        values[0] = NULL;
        ((CNodeToken *)node)->Token.Integer = -((CNodeToken *)node)->Token.Integer;
        break;
    case 44:
    case 45:
        node = values[0];
        values[0] = NULL;
        ((CNodeToken *)node)->Token.Type = TOKEN_HALF;
        ((CNodeToken *)node)->Token.Float = ((CNodeToken *)node)->Token.Unsigned;
        break;
    case 46:
        node = values[0];
        values[0] = NULL;
        ((CNodeToken *)node)->Token.Type = TOKEN_HALF;
        ((CNodeToken *)node)->Token.Float = -(double)((CNodeToken *)node)->Token.Unsigned;
        break;
    case 49:
        node = values[0];
        values[0] = NULL;
        ((CNodeToken *)node)->Token.Float = -((CNodeToken *)node)->Token.Float;
        break;
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
        node = new CNodeCode(&Token, Opcode, Modifiers, Controls);
        CheckProduction(node);
        break;
    case 61:
    case 62:
    case 63:
        node = new CNodeToken(&Token);
        CheckProduction(node);
        break;
    }

    for (unsigned int index = 0; index < count; index++) {
        delete values[index];
    }
    if (bFatal) {
        delete node;
        return;
    }
    CNodeList *entry = new CNodeList(node, Stack, "Stack");
    if (!entry) {
        Errors->Error(&Token, 0, "internal error: out of memory");
        bFatal = 1;
        bError = 1;
        return;
    }
    Stack = entry;
}

// Assembles the text that the tokenizer reads. Invented name.
int CShaderAssembler::Assemble(CShaderTokenizer *tokenizer, unsigned int flags,
    CShaderNameLookup *lookup, ID3DXBuffer **code)
{
    int result;
    if (flags & ~(ASSEMBLER_DEBUG | ASSEMBLER_NO_VALIDATION)) {
        return D3DERR_INVALIDCALL;
    }
    if (!code) {
        return D3DERR_INVALIDCALL;
    }
    *code = NULL;
    delete Stack;
    delete Code;
    delete Registers;
    ParsedAssembler = this;
    Model = MODEL_UNKNOWN;
    Tokenizer = tokenizer;
    Errors = &tokenizer->Errors;
    Validator = NULL;
    Place = NULL;
    Stack = NULL;
    Code = NULL;
    CodeCount = 0;
    CodeCapacity = 0;
    ValidCount = 0;
    CommentCount = 0;
    bError = 0;
    bFatal = 0;
    ErrorNumber = 0;
    Flags = flags;
    Text = NULL;
    TextLength = 0;
    EntryPoint = NULL;
    if (lookup) {
        Flags = flags | ASSEMBLER_NO_VALIDATION;
        Lookup = lookup;
        Registers = new CFragmentRegisters;
        if (!Registers) {
            return E_OUTOFMEMORY;
        }
    }
    const char *file;
    Tokenizer->GetPlace(&file, NULL);
    if (!file) {
        Tokenizer->GetSource(&Text, &TextLength);
    }
    result = Tokenizer->EnterBlock(LEXER_ASSEMBLY);
    if (FAILED(result)) {
        return result;
    }

    NextSymbol();
    if (Token.Type == TOKEN_IDENTIFIER) {
        ShaderProfile profile;
        if (SUCCEEDED(FindProfile(Token.Name, 1, &profile))) {
            Token.Type = TOKEN_VERSION;
            Token.Integer = profile.Version;
        }
    }
    if (Token.Type != TOKEN_VERSION) {
        Errors->Error(&Token, 2001, "shader version expected");
        result = D3DXERR_INVALIDDATA;
        goto failed;
    }
    if (Token.Integer == 0xfffe0100) {
        Errors->Warning(&Token, 2015, "vs_1_0 is no longer supported; using vs_1_1");
        Token.Integer = 0xfffe0101;
    }
    if (Token.Integer == 0xffff0100) {
        Errors->Warning(&Token, 2015, "ps_1_0 is no longer supported; using ps_1_1");
        Token.Integer = 0xffff0101;
    }
    switch (Token.Unsigned) {
    case 0xfffe0101:
        Model = MODEL_VS_1_1;
        break;
    case 0xfffe0200:
        Model = MODEL_VS_2_0;
        break;
    case 0xfffe0201:
        Model = MODEL_VS_2_X;
        break;
    case 0xfffe02ff:
        Model = MODEL_VS_2_SW;
        break;
    case 0xfffe0300:
        Model = MODEL_VS_3_0;
        break;
    case 0xfffe03ff:
        Model = MODEL_VS_3_SW;
        break;
    case 0xffff0101:
        Model = MODEL_PS_1_1;
        break;
    case 0xffff0102:
        Model = MODEL_PS_1_2;
        break;
    case 0xffff0103:
        Model = MODEL_PS_1_3;
        break;
    case 0xffff0104:
        Model = MODEL_PS_1_4;
        break;
    case 0xffff0200:
        Model = MODEL_PS_2_0;
        break;
    case 0xffff0201:
        Model = MODEL_PS_2_X;
        break;
    case 0xffff02ff:
        Model = MODEL_PS_2_SW;
        break;
    case 0xffff0300:
        Model = MODEL_PS_3_0;
        break;
    case 0xffff03ff:
        Model = MODEL_PS_3_SW;
        break;
    default:
        Errors->Error(&Token, 2002, "unrecognized shader version");
        result = D3DXERR_INVALIDDATA;
        goto failed;
    }
    if (Registers) {
        if (!(Model >= MODEL_VS_1_1 && Model <= MODEL_VS_2_SW)) {
            Errors->Error(&Token, 2001, "only vs_1_1, vs_2_0, vs_2_x, and vs_2_sw are supported "
                "for assembly fragments");
        }
        Token.Unsigned = 0x7ffe0000 | (((Token.Unsigned >> 8) & 0xff) << 8)
            | (Token.Unsigned & 0xff);
    }

    if (!(Flags & ASSEMBLER_NO_VALIDATION)) {
        HMODULE module = GetModuleHandleA("d3d9.dll");
        if (!module) {
            module = LoadLibraryA("d3d9.dll");
        }
        if (module) {
            IShaderValidator *(__stdcall *create)() = (IShaderValidator *(__stdcall *)())
                GetProcAddress(module, "Direct3DShaderValidatorCreate9");
            if (create) {
                Validator = create();
                if (Validator) {
                    result = Validator->Begin(ReportValidation, this, 0);
                    if (FAILED(result)) {
                        goto failed;
                    }
                }
            }
        }
    }
    result = WriteWord(Token.Integer);
    if (FAILED(result)) {
        goto failed;
    }
    result = Validate(&Token);
    if (FAILED(result)) {
        goto failed;
    }
    if (bError) {
        result = D3DXERR_INVALIDDATA;
        goto failed;
    }
    if (ParseAssembly()) {
        bError = 1;
    }
    if (bError) {
        result = D3DXERR_INVALIDDATA;
        goto failed;
    }
    if (Text) {
        const char *end;
        Tokenizer->GetSource(&end, NULL);
        if (Text < end && Text + TextLength > end) {
            TextLength = end - Text;
        }
    }
    if (Registers) {
        result = WriteFragmentInfo();
        if (FAILED(result)) {
            goto failed;
        }
    }
    if (Flags & ASSEMBLER_DEBUG) {
        result = WriteDebugInfo();
        if (FAILED(result)) {
            goto failed;
        }
    }
    result = WriteWord(0xffff);
    if (FAILED(result)) {
        goto failed;
    }
    result = Validate(&Token);
    if (FAILED(result)) {
        goto failed;
    }
    if (Validator) {
        result = Validator->End();
        if (FAILED(result)) {
            goto failed;
        }
    }
    if (Errors->GetErrorCount()) {
        result = D3DXERR_INVALIDDATA;
        goto failed;
    }
    result = CreateBuffer(code);
    if (FAILED(result)) {
        goto failed;
    }
    result = S_OK;
    goto done;
failed:
    bError = 1;
done:
    if (Validator) {
        Validator->Release();
        Validator = NULL;
    }
    Tokenizer->LeaveBlock();
    return result;
}
