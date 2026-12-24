// shader_source.cpp -- the text of a D3DX 9 shader: its memory, its messages and its tokens
//
// Every name is invented: the library keeps none.
#include "shader_source.h"
#include "shader_parser.h"
#include "buffer.h"
#include <ctype.h>
#include <malloc.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

HRESULT D3DXCreateBuffer(unsigned long size, ID3DXBuffer **buffer);

// Constructs an empty memory. Invented name.
CShaderMemory::CShaderMemory()
{
    First = NULL;
}

// Frees every block. Invented name.
CShaderMemory::~CShaderMemory()
{
    while (First) {
        ShaderMemoryBlock *next = First->Next;
        delete First;
        First = next;
    }
}

// Returns a block of memory. Invented name.
void *CShaderMemory::Allocate(unsigned int size)
{
    ShaderMemoryBlock *block = (ShaderMemoryBlock *)new char[sizeof(ShaderMemoryBlock) + size];
    if (!block) {
        return NULL;
    }
    block->Next = First;
    First = block;
    return block + 1;
}

// Frees the newest block. The loop never ends for an older one. Invented name.
void CShaderMemory::Free(void *data)
{
    data = (ShaderMemoryBlock *)data - 1;
    while (First) {
        if (First == data) {
            First = First->Next;
            delete (ShaderMemoryBlock *)data;
        }
    }
}

// Constructs an empty list of messages. Invented name.
CShaderErrors::CShaderErrors()
{
    Last = NULL;
    Length = 0;
    ErrorCount = 0;
    WarningCount = 0;
    WarningLevel = 1;
    Count = 0;
    Numbers = NULL;
    States = NULL;
}

// Deletes the messages and the list of warnings. Invented name.
CShaderErrors::~CShaderErrors()
{
    while (Last) {
        ShaderMessage *next = Last->Next;
        delete Last;
        Last = next;
    }
    delete[] Numbers;
    delete[] States;
}

// Sets the highest level of the warnings that are shown. Invented name.
int CShaderErrors::SetWarningLevel(unsigned int level)
{
    if (level > 4) {
        return E_FAIL;
    }
    WarningLevel = level;
    return S_OK;
}

// Finds a warning by its number and enters it when it is new. Invented name.
int CShaderErrors::FindWarning(unsigned int number, unsigned int *index)
{
    int result = S_OK;
    unsigned int *copy = NULL;
    unsigned int first = 0;
    unsigned int last = Count;
    unsigned int middle = (first + last) / 2;
    while (first < last) {
        if (number > Numbers[middle]) {
            first = middle + 1;
        } else if (number < Numbers[middle]) {
            last = middle;
        } else {
            break;
        }
        middle = (first + last) / 2;
    }

    if (first >= last) {
        if (Count == (Count & (~Count + 1))) {
            copy = new unsigned int[Count ? Count * 2 : 1];
            if (!copy) {
                result = E_OUTOFMEMORY;
                goto done;
            }
            memcpy(copy, States, Count * sizeof(unsigned int));
            delete[] States;
            States = copy;
            copy = new unsigned int[Count ? Count * 2 : 1];
            if (!copy) {
                result = E_OUTOFMEMORY;
                goto done;
            }
            memcpy(copy, Numbers, Count * sizeof(unsigned int));
            delete[] Numbers;
            Numbers = copy;
            copy = NULL;
        }
        for (unsigned int i = Count; i > middle; i--) {
            Numbers[i] = Numbers[i - 1];
            States[i] = States[i - 1];
        }
        Numbers[middle] = number;
        States[middle] = 1;
        Count++;
    }
    if (index) {
        *index = middle;
    }

done:
    delete[] copy;
    return result;
}

// Adds a line to the messages. Invented name.
int CShaderErrors::AddMessage(const char *text)
{
    unsigned int size = strlen(text) + 1;
    ShaderMessage *message = (ShaderMessage *)new char[sizeof(ShaderMessage *) + size];
    if (!message) {
        return E_OUTOFMEMORY;
    }
    message->Next = Last;
    Last = message;
    Length += size - 1;
    memcpy(message->Text, text, size);
    return S_OK;
}

// Returns all messages as one text. Invented name.
int CShaderErrors::GetMessages(ID3DXBuffer **messages)
{
    if (messages) {
        if (!Length) {
            *messages = NULL;
        } else {
            int result = D3DXCreateBuffer(Length + 1, messages);
            if (FAILED(result)) {
                return result;
            }
            char *place = (char *)(*messages)->GetBufferPointer() + Length;
            *place = 0;
            for (ShaderMessage *message = Last; message; message = message->Next) {
                unsigned int size = strlen(message->Text);
                place -= size;
                memcpy(place, message->Text, size);
            }
        }
    }
    return S_OK;
}

// Returns the number of errors. Invented name.
int CShaderErrors::GetErrorCount()
{
    return ErrorCount;
}

// Constructs a lexer without a text. Invented name.
CShaderLexer::CShaderLexer()
{
    Position = NULL;
    End = NULL;
    Place.File = NULL;
    Place.Line = 1;
    Memory = NULL;
    Errors = NULL;
}

// The lexer owns nothing. Invented name.
CShaderLexer::~CShaderLexer()
{
}

// Sets the text to cut up. Invented name.
int CShaderLexer::Open(const char *text, unsigned int size, const char *file, int line,
    CShaderMemory *memory, CShaderErrors *errors)
{
    if (!memory || !errors) {
        return E_FAIL;
    }
    if (size == -1) {
        size = text ? strlen(text) : 0;
    }
    if (!text && size) {
        return E_FAIL;
    }
    Position = text;
    End = text + size;
    Place.File = file;
    Place.Line = line;
    Memory = memory;
    Errors = errors;
    return S_OK;
}

// Moves to the end of the line; a '\' in front of it joins the next line. Invented name.
int CShaderLexer::SkipToEndOfLine()
{
    while (Position < End) {
        if (*Position == '\n') {
            return 1;
        }
        if (*Position == '\\' && Position + 1 < End && Position[1] == '\n') {
            Position += 2;
            Place.Line++;
        } else if (*Position == '\\' && Position + 2 < End && Position[1] == '\r'
                   && Position[2] == '\n') {
            Position += 3;
            Place.Line++;
        } else {
            Position++;
        }
    }
    return 0;
}

// Reads a number with a point; returns its length. Invented name.
int CShaderLexer::ReadFloat(const char *text, double *value)
{
    const char *place = text;
    if (place < End && isdigit(*place)) {
        place++;
        while (place < End && isdigit(*place)) {
            place++;
        }
        if (place >= End || *place != '.') {
            return 0;
        }
        place++;
        while (place < End && isdigit(*place)) {
            place++;
        }
    } else if (place + 1 < End && place[0] == '.' && isdigit(place[1])) {
        place += 2;
        while (place < End && isdigit(*place)) {
            place++;
        }
    } else {
        return 0;
    }

    if (place + 1 < End && tolower(place[0]) == 'e' && isdigit(place[1])) {
        place += 2;
        while (place < End && isdigit(*place)) {
            place++;
        }
    } else if (place + 2 < End && tolower(place[0]) == 'e' && place[1] == '-'
               && isdigit(place[2])) {
        place += 3;
        while (place < End && isdigit(*place)) {
            place++;
        }
    }

    if (value) {
        unsigned int length = place - text;
        char *copy = (char *)_alloca(length + 1);
        memcpy(copy, text, length);
        copy[length] = 0;
        *value = atof(copy);
    }
    return place - text;
}

// Reads a name and keeps a copy of it; returns its length. Invented name.
int CShaderLexer::ReadName(const char *text, const char **name)
{
    if (text >= End || !isalpha(*text) && *text != '_') {
        return 0;
    }
    const char *place = text + 1;
    while (place < End && (isalnum(*place) || *place == '_')) {
        place++;
    }
    unsigned int length = place - text;
    char *copy = (char *)Memory->Allocate(length + 1);
    if (!copy) {
        return 0;
    }
    memcpy(copy, text, length);
    copy[length] = 0;
    *name = copy;
    return length;
}

// Reads an operator of one, two or three characters; returns its length. Invented name.
int CShaderLexer::ReadSymbol(const char *text, char *symbol)
{
    *(int *)symbol = 0;
    symbol[0] = text[0];
    if (text + 1 < End) {
        if (text[0] == '#' && (text[1] == '#' || text[1] == '@')) {
            symbol[1] = text[1];
            return 2;
        }
        if (text[0] == text[1]) {
            switch (text[0]) {
            case '&':
            case '+':
            case '-':
            case ':':
            case '=':
            case '|':
                symbol[1] = text[1];
                return 2;
            case '<':
            case '>':
                symbol[1] = text[1];
                if (text + 2 < End && text[2] == '=') {
                    symbol[2] = '=';
                    return 3;
                }
                return 2;
            case '.':
                if (text + 2 < End && text[2] == '.') {
                    symbol[1] = text[1];
                    symbol[2] = text[2];
                    return 3;
                }
                break;
            }
        } else if (text[1] == '=') {
            switch (text[0]) {
            case '!':
            case '%':
            case '&':
            case '*':
            case '+':
            case '-':
            case '/':
            case '<':
            case '>':
            case '^':
            case '|':
                symbol[1] = '=';
                return 2;
            }
        } else if (text[0] == '-' && text[1] == '>') {
            symbol[1] = text[1];
            return 2;
        }
    }
    return 1;
}

// Reads the letter behind a number with a point; returns its length. Invented name.
int CShaderLexer::ReadFloatSuffix(const char *text, int *type)
{
    const char *place = text;
    int suffix = TOKEN_HALF;
    if (place >= End) {
        return 0;
    }
    switch (tolower(*place)) {
    case 'f':
        suffix = TOKEN_DOUBLE;
        place++;
        break;
    case 'h':
        suffix = TOKEN_FLOAT;
        place++;
        break;
    }
    if (type) {
        *type = suffix;
    }
    return place - text;
}

// Reads the letters behind an integer; returns their number. Invented name.
int CShaderLexer::ReadIntegerSuffix(const char *text, int *type)
{
    const char *place = text;
    int bLong = 0;
    int bUnsigned = 0;
    for (; place < End; place++) {
        if (!bUnsigned && tolower(*place) == 'u') {
            bUnsigned = 1;
        } else if (!bLong && tolower(*place) == 'l') {
            bLong = 1;
        } else {
            break;
        }
    }
    if (type) {
        if (bUnsigned) {
            *type = TOKEN_BOOLEAN;
        } else if (bLong) {
            *type = TOKEN_UNSIGNED;
        }
    }
    return place - text;
}

// Sets what is to happen with a warning. Invented name.
int CShaderErrors::SetWarning(unsigned int number, unsigned int state)
{
    int result = FindWarning(number, &number);
    if (FAILED(result)) {
        return result;
    }
    if (state == WARNING_DEFAULT) {
        States[number] &= WARNING_SHOWN;
        States[number] |= 1;
    } else if (state == WARNING_ONCE) {
        States[number] |= WARNING_ONCE;
    } else {
        States[number] &= ~WARNING_LEVEL;
        States[number] |= state & WARNING_LEVEL;
    }
    return result;
}

// Adds an error at the place of a token. Invented name.
int CShaderErrors::Error(const ShaderToken *token, int number, const char *format, ...)
{
    char text[4096];
    char *place = text;
    int left = sizeof(text) - 2;
    int length;
    if (token) {
        if (token->File) {
            length = _snprintf(place, left, "%s", token->File);
            if (length < 0) {
                length = left;
            }
            place += length;
            left -= length;
        }
        length = _snprintf(place, left, "(%u): ", token->Line ? token->Line : 1);
        if (length < 0) {
            length = left;
        }
        place += length;
        left -= length;
    }
    if (number) {
        length = _snprintf(place, left, "error X%u: ", number);
        if (length < 0) {
            length = left;
        }
        place += length;
        left -= length;
    }
    va_list arguments;
    va_start(arguments, format);
    length = _vsnprintf(place, left, format, arguments);
    if (length < 0) {
        length = left;
    }
    place += length;
    place[0] = '\n';
    place[1] = 0;
    ErrorCount++;
    return AddMessage(text);
}

// Adds a warning at the place of a token if its level is wanted. Invented name.
int CShaderErrors::Warning(const ShaderToken *token, int number, const char *format, ...)
{
    char text[4096];
    char *place = text;
    int left = sizeof(text) - 2;
    int length;
    unsigned int index;
    int result = FindWarning(number, &index);
    if (FAILED(result)) {
        return result;
    }

    const char *kind;
    int *count;
    unsigned int level = States[index] & WARNING_LEVEL;
    if (level == WARNING_AS_ERROR) {
        kind = "error";
        count = &ErrorCount;
    } else {
        count = &WarningCount;
        kind = "warning";
        if (!WarningLevel || !level || WarningLevel < level
            || (States[index] & WARNING_ONCE) && (States[index] & WARNING_SHOWN)) {
            return S_OK;
        }
        States[index] |= WARNING_SHOWN;
    }

    if (token) {
        if (token->File) {
            length = _snprintf(place, left, "%s", token->File);
            if (length < 0) {
                length = left;
            }
            place += length;
            left -= length;
        }
        length = _snprintf(place, left, "(%u): ", token->Line ? token->Line : 1);
        if (length < 0) {
            length = left;
        }
        place += length;
        left -= length;
    }
    if (number) {
        length = _snprintf(place, left, "%s X%u: ", kind, number);
        if (length < 0) {
            length = left;
        }
        place += length;
        left -= length;
    }
    va_list arguments;
    va_start(arguments, format);
    length = _vsnprintf(place, left, format, arguments);
    if (length < 0) {
        length = left;
    }
    place += length;
    place[0] = '\n';
    place[1] = 0;
    (*count)++;
    return AddMessage(text);
}

// Adds the error that a token does not belong where it stands. Invented name.
void CShaderErrors::Unexpected(int number, const ShaderToken *token)
{
    char text[256];
    switch (token->Type) {
    case TOKEN_VERSION:
        _snprintf(text, sizeof(text), "version token");
        break;
    case TOKEN_CHARACTER:
        _snprintf(text, sizeof(text), "token '%s'", token->Character);
        break;
    case TOKEN_INTEGER:
        _snprintf(text, sizeof(text), "integer '%u'", token->Integer);
        break;
    case TOKEN_UNSIGNED:
        _snprintf(text, sizeof(text), "integer '%dl'", token->Integer);
        break;
    case TOKEN_BOOLEAN:
        _snprintf(text, sizeof(text), "integer '%uul'", token->Integer);
        break;
    case TOKEN_HALF:
        _snprintf(text, sizeof(text), "float '%g'", token->Float);
        break;
    case TOKEN_FLOAT:
        _snprintf(text, sizeof(text), "float '%gh'", token->Float);
        break;
    case TOKEN_DOUBLE:
        _snprintf(text, sizeof(text), "float '%gf'", token->Float);
        break;
    case TOKEN_FLOAT_LITERAL:
        _snprintf(text, sizeof(text), "float '%gl'", token->Float);
        break;
    case TOKEN_IDENTIFIER:
        _snprintf(text, sizeof(text), "token '%s'", token->Name);
        break;
    case TOKEN_STRING:
    case TOKEN_STRING + 1:
        _snprintf(text, sizeof(text), "string constant");
        break;
    case TOKEN_END_OF_LINE:
        _snprintf(text, sizeof(text), "end of line");
        break;
    case TOKEN_END_OF_FILE:
        _snprintf(text, sizeof(text), "end of file");
        break;
    default:
        _snprintf(text, sizeof(text), "token");
        break;
    }
    Error(token, number, "syntax error : unexpected %s", text);
}

// Skips spaces and comments; returns whether a line ended. Invented name.
int CShaderLexer::SkipSpace()
{
    int bNewLine = 0;
    while (Position < End) {
        if (*Position == '\n') {
            Position++;
            Place.Line++;
            bNewLine = 1;
        } else if (*Position == '\\' && Position + 1 < End && Position[1] == '\n') {
            Position += 2;
            Place.Line++;
        } else if (*Position == '\\' && Position + 2 < End && Position[1] == '\r'
                   && Position[2] == '\n') {
            Position += 3;
            Place.Line++;
        } else if (isspace(*Position) || *Position == '\r') {
            Position++;
        } else if (*Position == '/' && Position + 1 < End && Position[1] == '/') {
            SkipToEndOfLine();
        } else if ((Flags & LEXER_ASSEMBLY) && *Position == ';') {
            SkipToEndOfLine();
        } else if (*Position == '/' && Position + 1 < End && Position[1] == '*') {
            Position += 2;
            while (Position < End) {
                if (*Position == '*' && Position + 1 < End && Position[1] == '/') {
                    break;
                }
                if (*Position == '\n') {
                    Place.Line++;
                }
                Position++;
            }
            if (Position < End) {
                Position += 2;
            } else {
                Errors->Error(&Place, 1001, "comment continues past end of file");
            }
        } else {
            break;
        }
    }
    return bNewLine;
}

// Reads a number that starts with '0'; returns its length. Invented name.
int CShaderLexer::ReadOctal(const char *text, int *value)
{
    if (text >= End || *text != '0') {
        return 0;
    }
    int number = 0;
    int bTruncated = 0;
    const char *place = text + 1;
    while (place < End && *place >= '0' && *place <= '7') {
        if (number & 0xe0000000) {
            bTruncated = 1;
        }
        number = number * 8 + *place - '0';
        place++;
    }
    if (value) {
        *value = number;
    }
    if (bTruncated) {
        Errors->Error(&Place, 1003, "octal value truncated to 32bits");
    }
    return place - text;
}

// Reads one character of a string or its escape sequence; returns the length. Invented name.
int CShaderLexer::ReadCharacter(const char *text, int *value)
{
    if (text >= End) {
        return 0;
    }
    const char *place;
    if (*text == '\\' && !(Flags & LEXER_ESCAPES)) {
        place = text + 1;
        if (place >= End) {
            Errors->Error(&Place, 1007, "character continues past end of file");
        }
        switch (*place) {
        case 'a':
            *value = '\a';
            break;
        case 'b':
            *value = '\b';
            break;
        case 'f':
            *value = '\f';
            break;
        case 'n':
            *value = '\n';
            break;
        case 'r':
            *value = '\r';
            break;
        case 't':
            *value = '\t';
            break;
        case 'v':
            *value = '\v';
            break;
        default:
            if (*place >= '0' && *place <= '7') {
                const char *end = place + 3 < End ? place + 3 : End;
                int number = 0;
                while (place < end && *place >= '0' && *place <= '7') {
                    number = number * 8 + *place - '0';
                    place++;
                }
                *value = number;
            } else if (*place == 'x' && place + 1 < End && isxdigit(place[1])) {
                place++;
                int number = 0;
                while (place < End && isxdigit(*place)) {
                    number *= 16;
                    if (*place >= 'a') {
                        number += *place - 'a' + 10;
                    } else if (*place >= 'A') {
                        number += *place - 'A' + 10;
                    } else {
                        number += *place - '0';
                    }
                    place++;
                }
                *value = number;
            } else {
                *value = *place++;
            }
            break;
        }
    } else {
        *value = *text;
        place = text + 1;
    }
    return place - text;
}

// Reads the version of an assembled shader, such as "vs.1.1"; returns its length. Invented name.
int CShaderLexer::ReadVersion(const char *text, int *version)
{
    if (!(Flags & LEXER_ASSEMBLY)) {
        return 0;
    }
    const char *place = text + 1;
    if (place >= End || !isalpha(*text) || !isalpha(*place)) {
        return 0;
    }
    place = text + 2;
    if (place >= End || *place != '.') {
        return 0;
    }
    place++;
    int number;
    int length = ReadDecimal(place, &number);
    if (!length || (unsigned int)number > 255) {
        return 0;
    }
    place += length;
    if (place >= End || *place != '.') {
        return 0;
    }
    place++;
    length = ReadDecimal(place, &number);
    if (!length) {
        length = ReadName(place, (const char **)&number);
        if (!length) {
            return 0;
        }
        number = 0;
    }
    if ((unsigned int)number > 255) {
        return 0;
    }
    place += length;
    char name[32];
    if (place - text >= sizeof(name)) {
        return 0;
    }
    memcpy(name, text, place - text);
    name[place - text] = 0;
    ShaderProfile profile;
    if (FAILED(FindProfile(name, 1, &profile))) {
        return 0;
    }
    *version = profile.Version;
    return place - text;
}

// Reads a character between single quotes; returns the length. Invented name.
int CShaderLexer::ReadCharacterLiteral(const char *text, int *value)
{
    if (text >= End || *text != '\'') {
        return 0;
    }
    const char *place = text + 1;
    int length = ReadCharacter(place, value);
    if (!length) {
        return 0;
    }
    place += length;
    if (place >= End || *place != '\'') {
        return 0;
    }
    return place - text + 1;
}

// Reads the next token of the text. Invented name.
int CShaderLexer::NextToken(unsigned int flags, ShaderToken *token)
{
    int length = 0;
    Flags = flags;
    token->File = Place.File;
    token->Line = Place.Line;
    if (SkipSpace()) {
        token->Type = TOKEN_END_OF_LINE;
    } else {
        token->File = Place.File;
        token->Line = Place.Line;
        if (Position >= End) {
            token->Type = TOKEN_END_OF_FILE;
        } else if ((length = ReadFloat(Position, &token->Float)) != 0) {
            token->Type = TOKEN_HALF;
            length += ReadFloatSuffix(Position + length, &token->Type);
        } else if ((length = ReadCharacterLiteral(Position, &token->Integer)) != 0) {
            token->Type = TOKEN_INTEGER;
        } else if ((length = ReadHexadecimal(Position, &token->Integer)) != 0
                   || (length = ReadOctal(Position, &token->Integer)) != 0
                   || (length = ReadDecimal(Position, &token->Integer)) != 0) {
            token->Type = TOKEN_INTEGER;
            length += ReadIntegerSuffix(Position + length, &token->Type);
        } else if ((length = ReadString(Position, &token->Name)) != 0) {
            token->Type = *Position == '"' ? TOKEN_STRING : TOKEN_STRING + 1;
        } else if ((length = ReadVersion(Position, &token->Integer)) != 0) {
            token->Type = TOKEN_VERSION;
        } else if ((length = ReadName(Position, &token->Name)) != 0) {
            token->Type = TOKEN_IDENTIFIER;
        } else {
            length = ReadSymbol(Position, token->Character);
            token->Type = TOKEN_CHARACTER;
        }
    }
    token->Text = Position;
    token->Length = length;
    Position += length;
    return S_OK;
}
