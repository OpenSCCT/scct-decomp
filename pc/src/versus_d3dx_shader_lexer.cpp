/* versus_d3dx_shader_lexer.cpp -- token reader of the D3DX8 shader assembler */

#include "versus_d3dx_shader_assembler.h"
#include <ctype.h>
#include <stdlib.h>
#include <string.h>

/* The two helpers take references: the scan position stays in memory across their calls to
   isspace. Their names are invented. */
static inline void SkipWord(char *&p, const char *&end)
{
    while (p < end && !isspace(*p))
        p++;
}

static inline void SkipSpace(char *&p, const char *&end)
{
    while (p < end && isspace(*p))
        p++;
}

/* CShaderAssembler::Lex: returns the next parser token. It skips white space and comments, and
   takes line numbers and file names from the #line directives that the preprocessor leaves. */
int CShaderAssembler::Lex()
{
    while (Cursor < SourceEnd) {
        char c = *Cursor;

        if (c == '\n') {
            Cursor++;
            Line++;
            LineStart = Cursor;
        } else if (isspace(c)) {
            Cursor++;
        } else if (c == '#' && Cursor == LineStart) {
            /* Reads the directive first and writes the file name later. */
            char *p = (char *)Cursor;
            Cursor++;
            while (Cursor < SourceEnd && *Cursor != '\n')
                Cursor++;

            if (Cursor - p > 5 && !memcmp(p, "#line", 5)) {
                SkipWord(p, Cursor);
                SkipSpace(p, Cursor);
                const char *number = p;
                SkipWord(p, Cursor);
                const char *numberEnd = p;

                while (p < Cursor && *p != '"')
                    p++;
                const char *name = p;
                if (p < Cursor) {
                    p++;
                    while (p < Cursor && *p != '"')
                        p++;
                }
                const char *nameEnd = p;

                UINT numberLength = numberEnd - number;
                UINT nameLength = nameEnd - name;
                if (numberLength >= sizeof(File))
                    numberLength = sizeof(File) - 1;
                if (nameLength >= sizeof(File))
                    nameLength = sizeof(File) - 1;

                if (numberLength) {
                    char text[256];
                    memcpy(text, number, numberLength);
                    text[numberLength] = 0;
                    Line = atoi(text) - 1;
                }

                /* The name still has its opening quote. */
                if (nameLength > 1) {
                    name++;
                    p = File;
                    while (name < nameEnd) {
                        *p = *name++;
                        if (*p == '\\' && name < nameEnd && *name == '\\')
                            name++;
                        p++;
                    }
                    *p = 0;
                }
            } else {
                Error(this, "preprocessor directives are not supported.");
            }
        } else if (c == ';' || (c == '/' && Cursor + 1 < SourceEnd && Cursor[1] == '/')) {
            Cursor++;
            while (Cursor < SourceEnd && *Cursor != '\n')
                Cursor++;
        } else if (c == '/' && Cursor + 1 < SourceEnd && Cursor[1] == '*') {
            Cursor += 2;
            for (;;) {
                if (Cursor >= SourceEnd) {
                    Error(this, "comment extends past end-of-file");
                    break;
                }
                if (*Cursor == '*' && Cursor + 1 < SourceEnd && Cursor[1] == '/') {
                    Cursor += 2;
                    break;
                }
                if (*Cursor == '\n') {
                    Line++;
                    LineStart = Cursor + 1;
                }
                Cursor++;
            }
        } else if (isalpha(c)) {
            const char *start = Cursor;
            Cursor++;
            while (Cursor < SourceEnd && (isalnum(*Cursor) || *Cursor == '_'))
                Cursor++;

            UINT length = Cursor - start;
            if (length >= sizeof(Token))
                length = sizeof(Token) - 1;
            memcpy(Token, start, length);
            Token[length] = 0;

            if (!strcmp(Token, "vs"))
                return TOKEN_VERTEX_SHADER;
            if (!strcmp(Token, "ps"))
                return TOKEN_PIXEL_SHADER;
            if (!strcmp(Token, "def"))
                return TOKEN_DEF;
            return DecodeOpcode();
        } else if (isdigit(c)) {
            const char *start = Cursor;
            int token = TOKEN_NUMBER;
            Cursor++;
            while (Cursor < SourceEnd) {
                if (!isdigit(*Cursor)) {
                    if ((Version && (*Cursor == '.' || *Cursor == 'e'))
                        || ((*Cursor == '+' || *Cursor == '-') && Cursor[-1] == 'e'))
                        token = TOKEN_FLOAT;
                    else
                        break;
                }
                Cursor++;
            }

            UINT length = Cursor - start;
            if (length >= sizeof(Token))
                length = sizeof(Token) - 1;
            memcpy(Token, start, length);
            Token[length] = 0;

            if (Version && Cursor < SourceEnd && *Cursor == 'f') {
                token = TOKEN_FLOAT;
                Cursor++;
            }
            return token;
        } else {
            Cursor++;
            return c;
        }
    }

    if (Cursor == SourceEnd) {
        Cursor++;
        return TOKEN_END;
    }
    return -1;
}
