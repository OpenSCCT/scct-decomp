// shader_macro_expansion.cpp -- the preprocessor of the D3DX 9 shader compiler: puts the tokens of a
// macro in place of its name
//
// Every name is invented: the library keeps none.
#include "d3dx_error.h"
#include "shader_tokenizer.h"
#include <string.h>

// Puts the tokens of a macro in front of the text. Returns 0 when it cannot. Its error messages
// tell what it does. Invented name.
int CShaderTokenizer::ExpandMacro(const ShaderToken *token, CNodeToken *parameters,
    CNodeToken *tokens)
{
    CNode *arguments = NULL;
    CNode *list = NULL;
    CNode **link;
    CNode **argumentLink;
    CNode **valueLink;
    CNodeToken *node;
    CNode *argument;
    CNodeToken *parameter;
    int bExpanded;
    int depth;

    if (!parameters) {
        link = &list;
        for (node = tokens; node; node = (CNodeToken *)node->Next) {
            *link = new CNodeToken(&node->Token);
            if (!*link) {
                goto fail;
            }
            link = &(*link)->Next;
        }
        *link = Pending;
        Pending = (CNodeToken *)list;
        return 1;
    }

    if (Pending) {
        node = Pending;
        Token = node->Token;
        if (Token.Type != TOKEN_CHARACTER || strcmp(Token.Character, "(") != 0) {
            goto fail;
        }
        Pending = (CNodeToken *)node->Next;
        node->Next = NULL;
        delete node;
    } else {
        if (Lexer->Position < Lexer->End && *Lexer->Position != '(') {
            goto fail;
        }
        if (FAILED(Lexer->NextToken(Flags, &Token))) {
            goto fail;
        }
        if (Token.Type != TOKEN_CHARACTER || strcmp(Token.Character, "(") != 0) {
            goto fail;
        }
    }

    valueLink = NULL;
    depth = 1;
    argumentLink = &arguments;
    while (depth) {
        if (Pending) {
            node = Pending;
            Token = node->Token;
            Pending = (CNodeToken *)node->Next;
            node->Next = NULL;
            delete node;
        } else if (FAILED(Lexer->NextToken(Flags, &Token))) {
            goto fail;
        }
        if (Token.Type == TOKEN_END_OF_FILE) {
            Errors.Error(token, 1515, "unexpected end of file in macro expansion");
            goto fail;
        }
        if (!*argumentLink) {
            *argumentLink = new CNodeList(NULL, NULL, "Arg");
            if (!*argumentLink) {
                goto fail;
            }
            valueLink = &(*argumentLink)->Value;
        }
        if (depth == 1 && Token.Type == TOKEN_CHARACTER
            && (Token.Character[0] == ',' || Token.Character[0] == ')') && !Token.Character[1]) {
            argumentLink = &(*argumentLink)->Next;
        } else {
            *valueLink = new CNodeToken(&Token);
            if (!*valueLink) {
                goto fail;
            }
            valueLink = &(*valueLink)->Next;
        }
        if (Token.Type == TOKEN_CHARACTER && !Token.Character[1]) {
            switch (Token.Character[0]) {
            case '(':
            case '[':
            case '{':
                depth++;
                break;
            case ')':
            case ']':
            case '}':
                depth--;
                break;
            }
        }
    }

    parameter = parameters;
    argument = arguments;
    while (parameter && argument && argument->Value) {
        parameter = (CNodeToken *)parameter->Next;
        argument = argument->Next;
    }
    if (parameter || argument) {
        Errors.Error(token, 1516, "not enough actual parameters for macro '%s'", token->Name);
        goto fail;
    }

    {
        int bString = 0;
        int bCharacter = 0;
        const ShaderToken *sign = NULL;
        link = &list;
        for (CNodeToken *part = tokens; part; part = (CNodeToken *)part->Next) {
            const ShaderToken *body = &part->Token;
            CNode **start = link;
            if (!bString && !bCharacter) {
                if (body->Type == TOKEN_CHARACTER && !strcmp(body->Character, "#")) {
                    sign = body;
                    bString = 1;
                    continue;
                }
                if (TOKEN_CHARACTER == body->Type && !strcmp(body->Character, "#@")) {
                    sign = body;
                    bCharacter = 1;
                    continue;
                }
            }
            parameter = NULL;
            if (body->Type == TOKEN_IDENTIFIER) {
                parameter = parameters;
                argument = arguments;
                while (parameter) {
                    if (!strcmp(parameter->Token.Name, body->Name)) {
                        break;
                    }
                    parameter = (CNodeToken *)parameter->Next;
                    argument = argument->Next;
                }
            }
            if (parameter) {
                for (CNodeToken *value = (CNodeToken *)argument->Value; value;
                     value = (CNodeToken *)value->Next) {
                    *link = new CNodeToken(&value->Token);
                    if (!*link) {
                        goto fail;
                    }
                    link = &(*link)->Next;
                }
            } else {
                *link = new CNodeToken(body);
                if (!*link) {
                    goto fail;
                }
                link = &(*link)->Next;
            }

            if (bString || bCharacter) {
                const char *end = NULL;
                unsigned int size = 1;
                CNodeToken *piece;
                for (piece = (CNodeToken *)*start; piece; piece = (CNodeToken *)piece->Next) {
                    if (end && end != piece->Token.Text) {
                        size++;
                    }
                    size += Quote(piece->Token.Text, piece->Token.Length, NULL);
                    end = piece->Token.Text + piece->Token.Length;
                }
                size++;
                unsigned int length = 0;
                char *buffer = (char *)Allocate(size);
                if (!buffer) {
                    goto fail;
                }
                char quote = bString ? '"' : '\'';
                buffer[length++] = quote;
                end = NULL;
                for (node = (CNodeToken *)*start; node; node = (CNodeToken *)node->Next) {
                    if (end && end != node->Token.Text) {
                        buffer[length++] = ' ';
                    }
                    length += Quote(node->Token.Text, node->Token.Length, buffer + length);
                    end = node->Token.Text + node->Token.Length;
                }
                buffer[length++] = quote;

                CShaderLexer lexer;
                ShaderToken value;
                if (FAILED(lexer.Open(buffer, length, sign->File, sign->Line, this, &Errors))) {
                    goto fail;
                }
                if (FAILED(lexer.NextToken(Flags, &value))) {
                    goto fail;
                }
                delete *start;
                *start = new CNodeToken(&value);
                if (!*start) {
                    goto fail;
                }
                link = &(*start)->Next;
                bCharacter = 0;
                bString = 0;
            }
        }
    }

    link = &list;
    while (*link) {
        node = (CNodeToken *)*link;
        CNodeToken *sign = (CNodeToken *)node->Next;
        CNodeToken *next = sign ? (CNodeToken *)sign->Next : NULL;
        ShaderToken *left = &node->Token;
        ShaderToken *middle = sign ? &sign->Token : NULL;
        ShaderToken *right = next ? &next->Token : NULL;
        if (sign && next && middle->Type == TOKEN_CHARACTER
            && !strcmp(middle->Character, "##")) {
            unsigned int size = left->Length + right->Length;
            char *buffer = (char *)Allocate(size);
            if (!buffer) {
                goto fail;
            }
            memcpy(buffer, left->Text, left->Length);
            memcpy(buffer + left->Length, right->Text, right->Length);
            CShaderLexer lexer;
            if (FAILED(lexer.Open(buffer, size, left->File, left->Line, this, &Errors))) {
                goto fail;
            }
            if (FAILED(lexer.NextToken(Flags, left))) {
                goto fail;
            }
            node->Next = next->Next;
            next->Next = NULL;
            delete sign;
        }
        link = &(*link)->Next;
    }
    *link = Pending;
    Pending = (CNodeToken *)list;
    list = NULL;
    bExpanded = 1;
    goto done;

fail:
    bExpanded = 0;

done:
    delete arguments;
    delete list;
    return bExpanded;
}
