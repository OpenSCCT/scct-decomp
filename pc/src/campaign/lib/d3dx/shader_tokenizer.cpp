// shader_tokenizer.cpp -- the preprocessor of the D3DX 9 shader compiler
//
// Every name is invented: the library keeps none.
#include "d3dx_error.h"
#include "shader_directives.h"
#include "shader_file.h"
#include "shader_tokenizer.h"
#include <float.h>
#include <locale.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CP_UTF8 65001
#define MAX_PATH 260

extern "C" __declspec(dllimport) DWORD __stdcall GetFullPathNameA(const char *name, DWORD size,
    char *path, char **filePart);

// Constructs a macro. Invented name.
ShaderMacro::ShaderMacro(const char *name, CNodeToken *parameters, CNodeToken *tokens)
{
    Name = name;
    Parameters = parameters;
    Tokens = tokens;
    Next = NULL;
}

// Deletes the macro and all behind it. Invented name.
// FAKEMATCH: the original calls the deleting destructor of another class without this pragma. What
// keeps the compiler from expanding it is not known.
#pragma optimize("y", off)
ShaderMacro::~ShaderMacro()
{
    delete Parameters;
    delete Tokens;
    delete Next;
}
#pragma optimize("y", on)

// Constructs a condition. Invented name.
ShaderCondition::ShaderCondition(int bTaken_, int bOuterActive_)
{
    bTaken = bTaken_;
    bOuterActive = bOuterActive_;
    bElse = 0;
    Next = NULL;
}

// Deletes the condition and all behind it. Invented name.
// FAKEMATCH: the original calls the deleting destructor of another class without this pragma. What
// keeps the compiler from expanding it is not known.
#pragma optimize("y", off)
ShaderCondition::~ShaderCondition()
{
    delete Next;
}
#pragma optimize("y", on)

// Constructs a file that is not open. Invented name.
CShaderFile::CShaderFile()
{
    Conditions = NULL;
    Include = NULL;
    Data = NULL;
    Size = 0;
    Name = NULL;
    Folder = NULL;
    Next = NULL;
}

// Closes the file and all behind it. Invented name.
// FAKEMATCH: the original calls the deleting destructor of another class without this pragma. What
// keeps the compiler from expanding it is not known.
#pragma optimize("y", off)
CShaderFile::~CShaderFile()
{
    delete Conditions;
    delete Next;
    if (Include && Data) {
        Include->Close(Data);
    }
}
#pragma optimize("y", on)

// Opens a file, through the program's own interface if there is one. Invented name.
int CShaderFile::Open(const void *name, int bWide, CShaderMemory *memory, CShaderErrors *errors,
    ID3DXInclude *include, int type, const void *parent)
{
    char path[MAX_PATH];
    int result;
    Include = include;
    if (bWide) {
        WideCharToMultiByte(CP_UTF8, 0, (LPCWSTR)name, -1, path, sizeof(path), NULL, NULL);
        name = path;
    }
    if (include) {
        unsigned int size = strlen((const char *)name) + 1;
        Name = (char *)memory->Allocate(size);
        if (!Name) {
            return E_OUTOFMEMORY;
        }
        memcpy(Name, name, size);
        result = Include->Open(type, Name, parent, &Data, &Size);
        if (FAILED(result)) {
            errors->Error(NULL, 1507, "failed to open source file: '%s'", name);
            return result;
        }
    } else {
        unsigned int length = GetFullPathNameA((const char *)name, 0, NULL, NULL);
        Folder = (char *)memory->Allocate(length + 1);
        if (!Folder) {
            return E_OUTOFMEMORY;
        }
        Name = (char *)memory->Allocate(length + 1);
        if (!Name) {
            return E_OUTOFMEMORY;
        }
        char *filePart;
        GetFullPathNameA((const char *)name, length, Folder, &filePart);
        Folder[length] = 0;
        memcpy(Name, Folder, length + 1);
        if (filePart) {
            *filePart = 0;
        }
        result = File.Open(Name, 0);
        if (FAILED(result)) {
            errors->Error(NULL, 1507, "failed to open source file: '%s'", name);
            return result;
        }
        Data = File.m_data;
        Size = File.m_size;
    }
    result = CShaderLexer::Open((const char *)Data, Size, Name, 1, memory, errors);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Opens a resource of a module. Invented name.
int CShaderFile::OpenResource(void *module, const void *name, int bWide, CShaderMemory *memory,
    CShaderErrors *errors)
{
    int result = Resource.Open((HMODULE)module, name, 0, bWide);
    if (FAILED(result)) {
        errors->Error(NULL, 1512, "failed to open resource");
        return result;
    }
    Data = Resource.m_data;
    Size = Resource.m_size;
    result = CShaderLexer::Open((const char *)Data, Size, NULL, 1, memory, errors);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Takes a text in memory. Invented name.
int CShaderFile::OpenMemory(const void *data, unsigned int size, CShaderMemory *memory,
    CShaderErrors *errors)
{
    if (size && !data) {
        return D3DERR_INVALIDCALL;
    }
    Data = data;
    Size = size;
    int result = CShaderLexer::Open((const char *)data, size, NULL, 1, memory, errors);
    if (FAILED(result)) {
        return result;
    }
    return S_OK;
}

// Constructs a block. Invented name.
ShaderBlock::ShaderBlock(unsigned int flags)
{
    Flags = flags;
    Next = NULL;
    Depth = 1;
}

// Deletes the block and all behind it. Invented name.
// FAKEMATCH: the original calls the deleting destructor of another class without this pragma. What
// keeps the compiler from expanding it is not known.
#pragma optimize("y", off)
ShaderBlock::~ShaderBlock()
{
    delete Next;
}
#pragma optimize("y", on)

// Constructs a tokenizer without a source; numbers are read in the "C" locale. Invented name.
CShaderTokenizer::CShaderTokenizer()
{
    DefaultTypeFlags = 0;
    bNewLine = 1;
    bError = 0;
    bFatal = 0;
    bDirective = 1;
    bActive = 1;
    bNextActive = 1;
    Stack = NULL;
    Pending = NULL;
    Blocks = NULL;
    Files = NULL;
    Lexer = NULL;
    memset(Macros, 0, sizeof(Macros));
    Flags = 1;
    Locale = _strdup(setlocale(LC_NUMERIC, NULL));
    if (!Locale || strcmp(Locale, "C") != 0) {
        setlocale(LC_NUMERIC, "C");
    }
    FloatControl = _controlfp(0, 0);
    _controlfp(_PC_53, _MCW_PC);
}

// Closes everything and restores the locale. Invented name.
CShaderTokenizer::~CShaderTokenizer()
{
    delete Stack;
    delete Pending;
    delete Blocks;
    delete Files;
    delete Macros[0];
    if (Locale && strcmp(Locale, "C") != 0) {
        setlocale(LC_NUMERIC, Locale);
    }
    if (Locale) {
        free(Locale);
    }
    _controlfp(FloatControl, _MCW_PC);
}

// Reads a block in braces with flags of its own. Invented name.
int CShaderTokenizer::EnterBlock(unsigned int flags)
{
    ShaderBlock *block = new ShaderBlock(flags);
    if (!block) {
        return E_OUTOFMEMORY;
    }
    block->Next = Blocks;
    Blocks = block;
    Flags = flags;
    return S_OK;
}

// Returns the file and the line that are being read. Invented name.
int CShaderTokenizer::GetPlace(const char **file, int *line)
{
    if (file) {
        *file = Lexer->Place.File;
    }
    if (line) {
        *line = Lexer->Place.Line;
    }
    return S_OK;
}

// Returns what is left of the outermost file. Invented name.
int CShaderTokenizer::GetSource(const char **text, unsigned int *size)
{
    CShaderFile *file = Files;
    while (file->Next) {
        file = file->Next;
    }
    if (text) {
        *text = file->Position;
    }
    if (size) {
        if (file->End >= file->Position) {
            *size = file->End - file->Position;
        } else {
            *size = 0;
        }
    }
    return S_OK;
}

// Returns the next symbol of a directive for the grammar. Invented name.
int CShaderTokenizer::NextSymbol()
{
    if (bNewLine || bFatal) {
        Token.Type = TOKEN_END_OF_LINE;
        return -1;
    }
    if (Pending) {
        CNodeToken *node = Pending;
        Token = node->Token;
        Pending = (CNodeToken *)node->Next;
        node->Next = NULL;
        delete node;
    } else if (FAILED(Lexer->NextToken(Flags | LEXER_ESCAPES, &Token))) {
        return -1;
    }

    switch (Token.Type) {
    case TOKEN_CHARACTER:
        if (!Token.Character[1]) {
            return Token.Character[0];
        }
        if (!Token.Character[2]) {
            if (Token.Character[1] == '=') {
                switch (Token.Character[0]) {
                case '<':
                    return DIRECTIVE_LESS_EQUAL;
                case '>':
                    return DIRECTIVE_GREATER_EQUAL;
                case '=':
                    return DIRECTIVE_EQUAL;
                case '!':
                    return DIRECTIVE_NOT_EQUAL;
                }
            } else if (Token.Character[0] == Token.Character[1]) {
                switch (Token.Character[0]) {
                case '&':
                    return DIRECTIVE_AND;
                case '|':
                    return DIRECTIVE_OR;
                }
            }
        }
        return DIRECTIVE_UNKNOWN;
    case TOKEN_INTEGER:
    case TOKEN_UNSIGNED:
    case TOKEN_BOOLEAN:
        return DIRECTIVE_INTEGER;
    case TOKEN_IDENTIFIER:
        if (bDirective) {
            bDirective = 0;
            if (bActive) {
                if (!strcmp(Token.Name, "define")) {
                    return DIRECTIVE_DEFINE;
                }
                if (!strcmp(Token.Name, "undef")) {
                    return DIRECTIVE_UNDEF;
                }
                if (!strcmp(Token.Name, "line")) {
                    return DIRECTIVE_LINE;
                }
                if (!strcmp(Token.Name, "include")) {
                    return DIRECTIVE_INCLUDE;
                }
                if (!strcmp(Token.Name, "error")) {
                    return DIRECTIVE_ERROR;
                }
                if (!strcmp(Token.Name, "if")) {
                    return DIRECTIVE_IF;
                }
                if (!strcmp(Token.Name, "ifdef")) {
                    return DIRECTIVE_IFDEF;
                }
                if (!strcmp(Token.Name, "ifndef")) {
                    return DIRECTIVE_IFNDEF;
                }
                if (!strcmp(Token.Name, "elif")) {
                    return DIRECTIVE_ELIF;
                }
                if (!strcmp(Token.Name, "else")) {
                    return DIRECTIVE_ELSE;
                }
                if (!strcmp(Token.Name, "endif")) {
                    return DIRECTIVE_ENDIF;
                }
                if (!strcmp(Token.Name, "pragma")) {
                    return DIRECTIVE_PRAGMA;
                }
            } else {
                if (!strcmp(Token.Name, "if")) {
                    return DIRECTIVE_IF_SKIPPED;
                }
                if (!strcmp(Token.Name, "ifdef")) {
                    return DIRECTIVE_IF_SKIPPED;
                }
                if (!strcmp(Token.Name, "ifndef")) {
                    return DIRECTIVE_IF_SKIPPED;
                }
                if (!strcmp(Token.Name, "else")) {
                    return DIRECTIVE_ELSE;
                }
                if (!strcmp(Token.Name, "endif")) {
                    return DIRECTIVE_ENDIF;
                }
                if (!strcmp(Token.Name, "elif")) {
                    ShaderCondition *condition = Files->Conditions;
                    if (!condition) {
                        return DIRECTIVE_ELIF;
                    }
                    if (condition->bOuterActive && !condition->bTaken) {
                        return DIRECTIVE_ELIF;
                    }
                    return DIRECTIVE_ELIF_SKIPPED;
                }
            }
            bDirective = 1;
        } else if (!strcmp(Token.Name, "defined")) {
            return DIRECTIVE_DEFINED;
        }
        return DIRECTIVE_NAME;
    case TOKEN_STRING:
        return DIRECTIVE_STRING;
    case TOKEN_END_OF_LINE:
        bNewLine = 1;
        return -1;
    case TOKEN_END_OF_FILE:
        bNewLine = 1;
        return -1;
    }
    return DIRECTIVE_UNKNOWN;
}

// Reports what the grammar does not accept. Invented name.
void SyntaxError(CShaderTokenizer *tokenizer, const char *format, ...)
{
    tokenizer->bError = 1;
    if (!tokenizer->bActive) {
        return;
    }
    if (!strcmp(format, "syntax error")) {
        if (tokenizer->bDirective && tokenizer->Token.Type == TOKEN_IDENTIFIER) {
            tokenizer->Errors.Error(&tokenizer->Token, 1504, "invalid preprocessor command '%s'",
                tokenizer->Token.Name);
        } else {
            tokenizer->Errors.Unexpected(1500, &tokenizer->Token);
        }
    } else {
        char message[256];
        va_list arguments;
        va_start(arguments, format);
        _vsnprintf(message, sizeof(message), format, arguments);
        message[sizeof(message) - 1] = 0;
        tokenizer->Errors.Error(&tokenizer->Token, 0, "%s", message);
    }
}

// Executes #line. Invented name.
int CShaderTokenizer::SetPlace(int line, const char *file)
{
    Lexer->Place.Line = line;
    if (Token.Type != TOKEN_END_OF_LINE) {
        Lexer->Place.Line--;
    }
    if (file) {
        Lexer->Place.File = file;
    }
    return S_OK;
}

// Executes #include. Invented name.
int CShaderTokenizer::IncludeFile()
{
    int result = Lexer->NextToken(Flags | LEXER_ESCAPES | LEXER_INCLUDE_NAME, &Token);
    if (FAILED(result)) {
        return result;
    }
    int type;
    switch (Token.Type) {
    case TOKEN_STRING:
        type = INCLUDE_LOCAL;
        break;
    case TOKEN_STRING + 1:
        type = INCLUDE_SYSTEM;
        break;
    default:
        SyntaxError(this, "syntax error");
        return E_FAIL;
    }

    const char *name = Token.Name;
    if (!Include && !Lexer->Place.File) {
        Errors.Error(&Token, 1505,
            "include interface required to support #include from resource or memory");
        bFatal = 1;
        bError = 1;
        return E_FAIL;
    }
    unsigned int depth = 0;
    CShaderFile *file;
    for (file = Files; file; file = file->Next) {
        depth++;
    }
    if (depth >= 32) {
        Errors.Error(&Token, 1506, "too many nested #includes");
        bFatal = 1;
        bError = 1;
        return E_FAIL;
    }

    char path[MAX_PATH];
    char *filePart;
    if (!Include) {
        GetFullPathNameA(name, sizeof(path), path, &filePart);
        if (strcmp(name, path) != 0) {
            char joined[MAX_PATH];
            _snprintf(joined, sizeof(joined), "%s%s", Files->Folder, name);
            GetFullPathNameA(joined, sizeof(path), path, &filePart);
        }
        name = path;
    }
    const void *parent = Files && Files->Include ? Files->Data : NULL;
    file = new CShaderFile;
    if (!file) {
        return E_OUTOFMEMORY;
    }
    result = file->Open(name, 0, this, &Errors, Include, type, parent);
    if (FAILED(result)) {
        bFatal = 1;
        bError = 1;
        delete file;
        return result;
    }
    file->Next = Files;
    Files = file;
    return S_OK;
}

// Executes #error. Invented name.
int CShaderTokenizer::PrintError()
{
    const char *text = Lexer->Position;
    Lexer->SkipToEndOfLine();
    if (bActive) {
        while (text < Lexer->Position && (*text == ' ' || *text == '\t')) {
            text++;
        }
        char message[256];
        unsigned int length = 0;
        while (length < sizeof(message) - 1 && text < Lexer->Position) {
            if ('\\' == *text && text + 1 < Lexer->Position && text[1] == '\n') {
                text += 2;
            } else if ('\\' == *text && text + 2 < Lexer->Position && text[1] == '\r'
                       && text[2] == '\n') {
                text += 3;
            } else {
                if (*text != '\r') {
                    message[length++] = *text;
                }
                text++;
            }
        }
        message[length] = 0;
        Errors.Error(&Token, 0, "error: %s", message);
        bFatal = 1;
        bError = 1;
    }
    return S_OK;
}

// Executes #if. Invented name.
int CShaderTokenizer::BeginCondition(int bCondition)
{
    ShaderCondition *condition = new ShaderCondition(bCondition, bActive);
    if (!condition) {
        return E_OUTOFMEMORY;
    }
    condition->Next = Files->Conditions;
    Files->Conditions = condition;
    bNextActive = bActive && bCondition;
    return S_OK;
}

// Executes #elif. Invented name.
int CShaderTokenizer::ElseCondition(int bCondition)
{
    ShaderCondition *condition = Files->Conditions;
    if (!condition) {
        Errors.Error(&Token, 1508, "unexpected #elif");
        bError = 1;
        return E_FAIL;
    }
    if (condition->bElse) {
        Errors.Error(&Token, 1513, "unexpected #elif following #else");
        bError = 1;
        return E_FAIL;
    }
    bNextActive = bCondition && !condition->bTaken && condition->bOuterActive;
    if (bCondition) {
        condition->bTaken = 1;
    }
    return S_OK;
}

// Executes #else. Invented name.
int CShaderTokenizer::ElseCondition()
{
    ShaderCondition *condition = Files->Conditions;
    if (!condition) {
        Errors.Error(&Token, 1509, "unexpected #else");
        bError = 1;
        return E_FAIL;
    }
    if (condition->bElse) {
        Errors.Error(&Token, 1514, "unexpected #else following #else");
        bError = 1;
        return E_FAIL;
    }
    bNextActive = !condition->bTaken && condition->bOuterActive;
    condition->bTaken = 1;
    condition->bElse = 1;
    return S_OK;
}

// Executes #endif. Invented name.
int CShaderTokenizer::EndCondition()
{
    ShaderCondition *condition = Files->Conditions;
    if (!condition) {
        Errors.Error(&Token, 1510, "unexpected #endif");
        bError = 1;
        return E_FAIL;
    }
    bNextActive = condition->bOuterActive;
    Files->Conditions = condition->Next;
    condition->Next = NULL;
    delete condition;
    return S_OK;
}

// Executes #pragma pack_matrix. Invented name.
int CShaderTokenizer::PragmaPackMatrix()
{
    const char *name;
    int result = Lexer->NextToken(Flags, &Token);
    if (FAILED(result)) {
        goto done;
    }
    if (Token.Type == TOKEN_CHARACTER && !strcmp(Token.Character, "(")) {
        result = Lexer->NextToken(Flags, &Token);
        if (FAILED(result)) {
            goto done;
        }
        if (Token.Type == TOKEN_IDENTIFIER) {
            name = Token.Name;
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
        } else {
            name = NULL;
        }
        if (Token.Type == TOKEN_CHARACTER && !strcmp(Token.Character, ")")) {
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
            if (Token.Type == TOKEN_END_OF_LINE || Token.Type == TOKEN_END_OF_FILE) {
                if (!name) {
                    DefaultTypeFlags = 0;
                    result = S_OK;
                    goto done;
                }
                if (!strcmp(name, "row_major")) {
                    DefaultTypeFlags = 0x400;
                    result = S_OK;
                    goto done;
                }
                if (!strcmp(name, "column_major")) {
                    DefaultTypeFlags = 0x800;
                    result = S_OK;
                    goto done;
                }
            }
        }
    }
    if (Token.Type != TOKEN_END_OF_LINE && Token.Type != TOKEN_END_OF_FILE) {
        Lexer->SkipToEndOfLine();
    }
    result = S_OK;

done:
    bNewLine = 1;
    return result;
}

// Executes #pragma warning( once|error|disable|default|1-4 : numbers; ... ). Invented name.
int CShaderTokenizer::PragmaWarning()
{
    unsigned int *states = NULL;
    unsigned int *numbers = NULL;
    unsigned int *spare = NULL;
    unsigned int *grown;
    unsigned int count;
    unsigned int state;
    unsigned int number;
    int result = Lexer->NextToken(Flags, &Token);
    if (FAILED(result)) {
        goto done;
    }
    if (Token.Type != TOKEN_CHARACTER || strcmp(Token.Character, "(") != 0) {
        goto skip;
    }
    result = Lexer->NextToken(Flags, &Token);
    if (FAILED(result)) {
        goto done;
    }
    count = 0;
    for (;;) {
        if (Token.Type == TOKEN_CHARACTER && !strcmp(Token.Character, ")")) {
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
            if (Token.Type != TOKEN_END_OF_LINE && Token.Type != TOKEN_END_OF_FILE) {
                goto skip;
            }
            for (unsigned int i = 0; i < count; i++) {
                result = Errors.SetWarning(numbers[i], states[i]);
                if (FAILED(result)) {
                    goto done;
                }
            }
            result = S_OK;
            goto done;
        }
        if (Token.Type == TOKEN_IDENTIFIER) {
            if (!strcmp(Token.Name, "once")) {
                state = WARNING_ONCE;
            } else if (!strcmp(Token.Name, "error")) {
                state = WARNING_AS_ERROR;
            } else if (!strcmp(Token.Name, "disable")) {
                state = 0;
            } else if (!strcmp(Token.Name, "default")) {
                state = WARNING_DEFAULT;
            } else {
                goto skip;
            }
        } else if (Token.Type == TOKEN_INTEGER || Token.Type == TOKEN_UNSIGNED
                   || Token.Type == TOKEN_BOOLEAN) {
            if (Token.Unsigned < 1 || Token.Unsigned > 4) {
                goto skip;
            }
            state = Token.Unsigned;
        } else {
            goto skip;
        }
        result = Lexer->NextToken(Flags, &Token);
        if (FAILED(result)) {
            goto done;
        }
        if (Token.Type != TOKEN_CHARACTER || strcmp(Token.Character, ":") != 0) {
            goto skip;
        }
        result = Lexer->NextToken(Flags, &Token);
        if (FAILED(result)) {
            goto done;
        }
        do {
            if (Token.Type != TOKEN_INTEGER && Token.Type != TOKEN_UNSIGNED
                && Token.Type != TOKEN_BOOLEAN) {
                goto skip;
            }
            number = Token.Unsigned;
            if (count == (count & (~count + 1))) {
                grown = new unsigned int[count ? count * 2 : 1];
                if (!grown) {
                    goto memory;
                }
                memcpy(grown, states, count * sizeof(unsigned int));
                delete states;
                states = grown;
                grown = new unsigned int[count ? count * 2 : 1];
                if (!grown) {
                    goto memory;
                }
                memcpy(grown, numbers, count * sizeof(unsigned int));
                delete numbers;
                numbers = grown;
            }
            numbers[count] = number;
            states[count] = state;
            count++;
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
        } while (Token.Type != TOKEN_CHARACTER || strcmp(Token.Character, ";") != 0
                 && strcmp(Token.Character, ")") != 0);
        if (!strcmp(Token.Character, ";")) {
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
            if (Token.Type == TOKEN_CHARACTER && !strcmp(Token.Character, ")")) {
                goto skip;
            }
        }
    }

skip:
    if (Token.Type != TOKEN_END_OF_LINE && Token.Type != TOKEN_END_OF_FILE) {
        Lexer->SkipToEndOfLine();
    }
    result = S_OK;
    goto done;

memory:
    result = E_OUTOFMEMORY;

done:
    delete states;
    delete numbers;
    delete spare;
    bNewLine = 1;
    return result;
}

// Returns the list that a name belongs to; there is only one. Invented name.
unsigned int CShaderTokenizer::HashName(const char *name)
{
    unsigned int hash = 0;
    for (unsigned int i = 0; name && name[i]; i++) {
        hash += name[i];
    }
    return hash % MACRO_BUCKETS;
}

// Adds a macro in place of one with the same name. Invented name.
int CShaderTokenizer::AddMacro(ShaderMacro *macro)
{
    ShaderMacro **link = &Macros[HashName(macro->Name)];
    while (*link) {
        int order = strcmp(macro->Name, (*link)->Name);
        if (order < 0) {
            break;
        }
        if (order == 0) {
            ShaderMacro *old = *link;
            *link = old->Next;
            old->Next = NULL;
            delete old;
            break;
        }
        link = &(*link)->Next;
    }
    macro->Next = *link;
    *link = macro;
    return S_OK;
}

// Finds a macro by its name. Invented name.
int CShaderTokenizer::FindMacro(const char *name, CNodeToken **parameters, CNodeToken **tokens)
{
    ShaderMacro *macro = Macros[HashName(name)];
    while (macro) {
        int order = strcmp(name, macro->Name);
        if (order < 0) {
            break;
        }
        if (order == 0) {
            if (parameters) {
                *parameters = macro->Parameters;
            }
            if (tokens) {
                *tokens = macro->Tokens;
            }
            return 1;
        }
        macro = macro->Next;
    }
    return 0;
}

// Writes a text so that it can stand in a string; returns its length. Invented name.
unsigned int CShaderTokenizer::Quote(const char *text, unsigned int length, char *buffer)
{
    unsigned int size = 0;
    int bEscaped = 0;
    int bString = 0;
    for (unsigned int i = 0; i != length; i++) {
        if (*text == '"') {
            if (buffer) {
                buffer[size] = '\\';
            }
            size++;
            if (!bEscaped) {
                bString = !bString;
            }
        }
        bEscaped = 0;
        if (bString && *text == '\\') {
            if (buffer) {
                buffer[size] = '\\';
            }
            size++;
            bEscaped = 1;
        }
        if (buffer) {
            buffer[size] = *text;
        }
        size++;
        text++;
    }
    return size;
}

// Reports a node that could not be made. Invented name.
CNode *CShaderTokenizer::CheckProduction(CNode *node)
{
    if (!node) {
        if (!bError) {
            Errors.Error(&Token, 0, "internal error: production failed");
            bError = 1;
        }
        return NULL;
    }
    return node;
}

// Executes #define. Invented name.
int CShaderTokenizer::DefineMacro(const char *name, int bParameters)
{
    int result;
    CNodeToken *token;
    CNode **link;
    ShaderMacro *macro = new ShaderMacro(name, NULL, NULL);
    if (!macro) {
        goto memory;
    }
    if (bParameters && Lexer->Position < Lexer->End && *Lexer->Position == '(') {
        link = (CNode **)&macro->Parameters;
        result = Lexer->NextToken(Flags, &Token);
        if (FAILED(result)) {
            goto done;
        }
        for (;;) {
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
            if (Token.Type != TOKEN_IDENTIFIER) {
                break;
            }
            for (token = macro->Parameters; token;
                 token = (CNodeToken *)token->Next) {
                if (!strcmp(Token.Name, token->Token.Name)) {
                    Errors.Error(&Token, 1511, "duplicate macro parameter '%s'", Token.Name);
                    break;
                }
            }
            *link = new CNodeToken(&Token);
            if (!*link) {
                goto memory;
            }
            link = &(*link)->Next;
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
            if (Token.Type != TOKEN_CHARACTER) {
                break;
            }
            if (!strcmp(",", Token.Character)) {
                continue;
            }
            if (!strcmp(")", Token.Character)) {
                goto body;
            }
            break;
        }
        if (Token.Type == TOKEN_END_OF_LINE || Token.Type == TOKEN_END_OF_FILE) {
            bNewLine = 1;
        }
        Errors.Unexpected(1500, &Token);
        bError = 1;
        result = E_FAIL;
        goto done;
    }

body:
    link = (CNode **)&macro->Tokens;
    for (;;) {
        if (Pending) {
            CNodeToken *node = Pending;
            Token = node->Token;
            Pending = (CNodeToken *)node->Next;
            node->Next = NULL;
            delete node;
            Token.File = Lexer->Place.File;
            Token.Line = Lexer->Place.Line;
        } else {
            result = Lexer->NextToken(Flags, &Token);
            if (FAILED(result)) {
                goto done;
            }
        }
        if (Token.Type == TOKEN_END_OF_LINE || Token.Type == TOKEN_END_OF_FILE) {
            break;
        }
        *link = new CNodeToken(&Token);
        if (!*link) {
            goto memory;
        }
        link = &(*link)->Next;
    }
    bNewLine = 1;
    result = AddMacro(macro);
    if (FAILED(result)) {
        goto done;
    }
    macro = NULL;
    result = S_OK;
    goto done;

memory:
    result = E_OUTOFMEMORY;

done:
    delete macro;
    return result;
}

// Executes #undef. Invented name.
int CShaderTokenizer::RemoveMacro(const char *name)
{
    ShaderMacro **link = &Macros[HashName(name)];
    while (*link) {
        int order = strcmp(name, (*link)->Name);
        if (order < 0) {
            break;
        }
        if (order == 0) {
            ShaderMacro *old = *link;
            *link = old->Next;
            old->Next = NULL;
            delete old;
            break;
        }
        link = &(*link)->Next;
    }
    return S_OK;
}

// Executes #pragma; unknown ones are left out. Invented name.
int CShaderTokenizer::Pragma()
{
    int result = Lexer->NextToken(Flags, &Token);
    if (SUCCEEDED(result)) {
        if (Token.Type == TOKEN_IDENTIFIER) {
            if (!strcmp(Token.Name, "pack_matrix")) {
                return PragmaPackMatrix();
            }
            if (!strcmp(Token.Name, "warning")) {
                return PragmaWarning();
            }
        }
        if (Token.Type != TOKEN_END_OF_LINE && Token.Type != TOKEN_END_OF_FILE) {
            Lexer->SkipToEndOfLine();
        }
        result = S_OK;
    }
    bNewLine = 1;
    return result;
}

// Returns the value of a name in the condition of an #if. Invented name.
int CShaderTokenizer::EvaluateName(const char *name)
{
    CNodeToken *parameters;
    CNodeToken *tokens;
    if (!FindMacro(name, &parameters, &tokens)) {
        return 0;
    }
    if (parameters) {
        Errors.Error(&Token, 1517,
            "functional defines in preprocessor expressions not yet implemented");
        return 1;
    }
    if (!tokens) {
        return 0;
    }
    if (tokens->Next || tokens->Token.Type < TOKEN_INTEGER
        || tokens->Token.Type > TOKEN_BOOLEAN) {
        return 1;
    }
    return tokens->Token.Integer;
}

// Defines the macros of the library itself and those of the program. Invented name.
int CShaderTokenizer::DefineMacros(const D3DXMACRO *macros)
{
    int result;
    CShaderLexer *lexer = Lexer;
    ShaderToken token;
    memset(&token, 0, sizeof(token));
    ShaderMacro *macro = new ShaderMacro("DIRECT3D", NULL, NULL);
    if (!macro) {
        goto memory;
    }
    result = AddMacro(macro);
    if (FAILED(result)) {
        goto done;
    }
    macro = new ShaderMacro("D3DX", NULL, NULL);
    if (!macro) {
        goto memory;
    }
    result = AddMacro(macro);
    if (FAILED(result)) {
        goto done;
    }
    token.Type = TOKEN_INTEGER;
    token.Integer = 0x900;
    macro = new ShaderMacro("DIRECT3D_VERSION", NULL, NULL);
    if (!macro) {
        goto memory;
    }
    macro->Tokens = new CNodeToken(&token);
    if (!macro->Tokens) {
        goto memory;
    }
    result = AddMacro(macro);
    if (FAILED(result)) {
        goto done;
    }
    token.Type = TOKEN_INTEGER;
    token.Integer = 0x900;
    macro = new ShaderMacro("D3DX_VERSION", NULL, NULL);
    if (!macro) {
        goto memory;
    }
    macro->Tokens = new CNodeToken(&token);
    if (!macro->Tokens) {
        goto memory;
    }
    result = AddMacro(macro);
    if (FAILED(result)) {
        goto done;
    }
    macro = NULL;
    if (macros) {
        CShaderLexer definition;
        Lexer = &definition;
        for (; macros->Name; macros++) {
            result = definition.Open(macros->Definition,
                macros->Definition ? strlen(macros->Definition) : 0, NULL, 0, this, &Errors);
            if (FAILED(result)) {
                goto done;
            }
            result = DefineMacro(macros->Name, 0);
            if (FAILED(result)) {
                goto done;
            }
        }
    }
    result = S_OK;
    goto done;

memory:
    result = E_OUTOFMEMORY;

done:
    Lexer = lexer;
    delete macro;
    return result;
}

// Opens a file as the source. Invented name.
int CShaderTokenizer::Open(const void *name, int bWide, const D3DXMACRO *macros,
    ID3DXInclude *include)
{
    Files = new CShaderFile;
    if (!Files) {
        return E_OUTOFMEMORY;
    }
    int result = Files->Open(name, bWide, this, &Errors, include, INCLUDE_LOCAL, NULL);
    if (FAILED(result)) {
        return result;
    }
    result = DefineMacros(macros);
    if (FAILED(result)) {
        return result;
    }
    Lexer = Files;
    Include = include;
    return S_OK;
}

// Opens a resource as the source. Invented name.
int CShaderTokenizer::OpenResource(void *module, const void *name, int bWide,
    const D3DXMACRO *macros, ID3DXInclude *include)
{
    Files = new CShaderFile;
    if (!Files) {
        return E_OUTOFMEMORY;
    }
    int result = Files->OpenResource(module, name, bWide, this, &Errors);
    if (FAILED(result)) {
        return result;
    }
    result = DefineMacros(macros);
    if (FAILED(result)) {
        return result;
    }
    Lexer = Files;
    Include = include;
    return S_OK;
}

// Takes a text in memory as the source. Invented name.
int CShaderTokenizer::OpenMemory(const void *data, unsigned int size, const D3DXMACRO *macros,
    ID3DXInclude *include)
{
    Files = new CShaderFile;
    if (!Files) {
        return E_OUTOFMEMORY;
    }
    int result = Files->OpenMemory(data, size, this, &Errors);
    if (FAILED(result)) {
        return result;
    }
    result = DefineMacros(macros);
    if (FAILED(result)) {
        return result;
    }
    Lexer = Files;
    Include = include;
    return S_OK;
}

// Returns the next token of the shader; executes directives and replaces macros on the way.
// Invented name.
int CShaderTokenizer::NextToken(ShaderToken *token)
{
    int result;
    CNodeToken *parameters;
    CNodeToken *tokens;
    for (;;) {
        if (bFatal) {
            result = E_FAIL;
            break;
        }
        if (Blocks && !Blocks->Depth) {
            result = S_OK;
            break;
        }
        if (Pending) {
            CNodeToken *node = Pending;
            *token = node->Token;
            Pending = (CNodeToken *)Pending->Next;
            node->Next = NULL;
            delete node;
            token->File = Lexer->Place.File;
            token->Line = Lexer->Place.Line;
            bNewLine = 0;
        } else {
            result = Lexer->NextToken(Flags, token);
            if (FAILED(result)) {
                return result;
            }
        }

        if (token->Type == TOKEN_CHARACTER && !strcmp("#", token->Character) && bNewLine) {
            DirectiveTokenizer = this;
            bNewLine = 0;
            bError = 0;
            bDirective = 1;
            bNextActive = bActive;
            if (ParseDirective()) {
                bError = 1;
            }
            delete Stack;
            Stack = NULL;
            if (!bNewLine && !bError) {
                result = Lexer->NextToken(Flags, &Token);
                if (FAILED(result)) {
                    return result;
                }
                if (Token.Type != TOKEN_END_OF_LINE && Token.Type != TOKEN_END_OF_FILE) {
                    if (bActive) {
                        Errors.Error(token, 1501,
                            "unexpected tokens following preprocessor directive");
                    }
                    bError = 1;
                } else {
                    bNewLine = 1;
                }
            }
            if (!bNewLine) {
                Lexer->SkipToEndOfLine();
                delete Pending;
                Pending = NULL;
                result = Lexer->NextToken(Flags, &Token);
                if (FAILED(result)) {
                    return result;
                }
                bNewLine = 1;
            }
            Lexer = Files;
            bActive = bNextActive;
            if (bActive) {
                *token = Token;
                return bFatal ? E_FAIL : S_OK;
            }
            continue;
        }

        if (token->Type == TOKEN_END_OF_FILE) {
            if (Files->Conditions) {
                Errors.Error(token, 1502, "unexpected end of file");
            }
            if (Files->Next) {
                CShaderFile *file = Files;
                Files = file->Next;
                file->Next = NULL;
                delete file;
                Lexer = Files;
                token->Type = TOKEN_END_OF_LINE;
                bNewLine = 1;
            }
            return S_OK;
        }
        if (token->Type == TOKEN_IDENTIFIER && FindMacro(token->Name, &parameters, &tokens)
            && ExpandMacro(token, parameters, tokens)) {
            continue;
        }
        if (TOKEN_IDENTIFIER == token->Type && !strcmp(token->Name, "__FILE__")) {
            token->Type = TOKEN_STRING;
            token->Name = Lexer->Place.File;
        } else if (token->Type == TOKEN_IDENTIFIER && !strcmp(token->Name, "__LINE__")) {
            token->Type = TOKEN_INTEGER;
            token->Integer = Lexer->Place.Line;
        }
        bNewLine = token->Type == TOKEN_END_OF_LINE;
        if (bActive) {
            if (Blocks && Blocks->Next) {
                if (token->Type == TOKEN_CHARACTER && !token->Character[1]) {
                    if (token->Character[0] == '{') {
                        Blocks->Depth++;
                    }
                    if (token->Character[0] == '}' && Blocks->Depth) {
                        Blocks->Depth--;
                    }
                }
                if (!Blocks->Depth) {
                    token->Type = TOKEN_END_OF_FILE;
                }
            }
            return S_OK;
        }
    }
    token->File = Lexer->Place.File;
    token->Line = Lexer->Place.Line;
    token->Type = TOKEN_END_OF_FILE;
    return result;
}

// Reads the rest of a block and returns to the one around it. Invented name.
int CShaderTokenizer::LeaveBlock()
{
    if (!Blocks) {
        return D3DERR_INVALIDCALL;
    }
    ShaderToken token;
    for (;;) {
        int result = NextToken(&token);
        if (FAILED(result)) {
            return result;
        }
        if (token.Type == TOKEN_END_OF_FILE) {
            break;
        }
    }
    ShaderBlock *block = Blocks;
    Blocks = block->Next;
    block->Next = NULL;
    delete block;
    Flags = Blocks ? Blocks->Flags : 1;
    return S_OK;
}
