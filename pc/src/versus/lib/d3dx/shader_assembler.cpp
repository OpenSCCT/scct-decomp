/* shader_assembler.cpp -- D3DX8 shader assembler (D3DXAssembleShader's worker) */

/* The lexer (Lex) and the mnemonic table (DecodeOpcode) are not matched yet and are left out. */

#include <ctype.h>
#include <locale.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "shader_assembler.h"
#include "../../core/windows_result_codes.h"
#include "../unicows/windows_dispatch_types.h"
#include "../../window/message_box.h"

extern "C" {
__declspec(dllimport) void __stdcall OutputDebugStringW(LPCWSTR text);
const WCHAR *__stdcall DXGetErrorString8W(HRESULT hr);
}

enum { MB_ICONERROR = 0x10 };

/* DXTraceW */
extern "C" HRESULT __stdcall DXTraceW(
    const char *file, DWORD line, HRESULT hr, const WCHAR *message, BOOL bPopMessageBox)
{
    WCHAR buffer[3000];
    WCHAR errorText[200];
    WCHAR lineText[50];

    swprintf(lineText, L"%ld", line);
    if (file && strlen(file) + 200 < 3000) {
        swprintf(buffer, L"%S(%s): ", file, lineText);
        OutputDebugStringW(buffer);
    }
    if (message)
        OutputDebugStringW(message);
    swprintf(errorText, L"%s (0x%0.8x)", DXGetErrorString8W(hr), hr);
    swprintf(buffer, L" (hr=%s)", errorText);
    OutputDebugStringW(buffer);
    OutputDebugStringW(L"\n");

    if (bPopMessageBox) {
        if (strlen(file) + wcslen(message) + wcslen(errorText) + wcslen(lineText) + 200 < 3000) {
            swprintf(buffer, L"File: %S\nLine: %s\nError Code: %s\nCalling: %s", file, lineText,
                errorText, message);
            pMessageBox(0, buffer, L"Unexpected error encountered", MB_ICONERROR);
        }
    }
    return hr;
}

/* CShaderAssembler::CShaderAssembler */
CShaderAssembler::CShaderAssembler()
{
    GShaderAssembler = this;
    bError = 0;
    ConstantsSize = 0;
    CodeSize = 0;
    ErrorCount = 0;
}

/* CShaderAssembler::~CShaderAssembler */
CShaderAssembler::~CShaderAssembler()
{
}

/* CShaderAssembler::Error */
void CShaderAssembler::Error(CShaderAssembler *assembler, const char *format, ...)
{
    char text[256];
    char message[256];
    va_list args;

    va_start(args, format);
    _vsnprintf(text, 256, format, args);
    text[255] = 0;
    _snprintf(message, 256, "%s(%d) : (Assembly Error) %s", assembler->File,
        assembler->LastLine ? assembler->LastLine : 1, text);
    message[255] = 0;
    assembler->Errors.Push(message);
    assembler->ErrorCount++;
    assembler->bError = 1;
}

/* CShaderAssembler::GetWriteMask */
DWORD CShaderAssembler::GetWriteMask(const char *text)
{
    DWORD mask = 0;
    DWORD component;
    DWORD previous;

    if (text && *text) {
        for (const char *p = text; *p; p++) {
            switch (*p) {
            case 'x':
            case 'r':
                component = 0;
                mask |= 0x00010000;
                break;
            case 'y':
            case 'g':
                component = 1;
                mask |= 0x00020000;
                break;
            case 'z':
            case 'b':
                component = 2;
                mask |= 0x00040000;
                break;
            case 'w':
            case 'a':
                component = 3;
                mask |= 0x00080000;
                break;
            default:
                goto invalid;
            }
            if (p != text && component <= previous)
                goto invalid;
            previous = component;
        }
        return mask;

invalid:
        Error(this, "invalid mask '%s'", text);
        bError = 1;
        return 0;
    }
    return 0x000f0000;
}

/* CShaderAssembler::GetSwizzle */
DWORD CShaderAssembler::GetSwizzle(const char *text)
{
    DWORD component = 0;
    DWORD swizzle = 0;
    const char *p = text;

    if (text && *text) {
        for (UINT shift = 16; shift < 24; shift += 2) {
            if (*p) {
                switch (*p) {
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
                p++;
            }
            swizzle |= component << shift;
        }
        if (*p) {
invalid:
            Error(this, "invalid swizzle '%s'", text);
            bError = 1;
            return 0;
        }
        return swizzle;
    }
    return 0x00e40000;
}

/* CShaderAssembler::GetRegister */
DWORD CShaderAssembler::GetRegister(char *text, DWORD offset, BOOL bIndexed)
{
    char *digits = text;
    while (*digits && isalpha(*digits))
        digits++;
    char *end = digits;
    while (*end && isdigit(*end))
        end++;

    BOOL bNumbered = *digits != 0;
    DWORD modifier = 0;
    if (bPixelShader && *end == '_') {
        if (!strcmp(end, "_bias")) {
            modifier = 0x02000000;
            end += 5;
        } else if (!strcmp(end, "_bx2")) {
            modifier = 0x04000000;
            end += 4;
        } else if (!strcmp(end, "_x2")) {
            modifier = 0x07000000;
            end += 3;
        } else if (!strcmp(end, "_dz") || !strcmp(end, "_db")) {
            modifier = 0x09000000;
            end += 3;
        } else if (!strcmp(end, "_dw") || !strcmp(end, "_da")) {
            modifier = 0x0a000000;
            end += 3;
        }
    }

    if (!*end) {
        if (!bIndexed) {
            offset = atoi(digits) & 0xfff;
            char saved = *digits;
            *digits = 0;

            if (bPixelShader) {
                if (!strcmp(text, "v") && bNumbered) {
                    if (offset < 8)
                        return modifier | offset | 0x10000000;
                } else if (!strcmp(text, "r") && bNumbered) {
                    if (offset < 8)
                        return modifier | offset;
                } else if (!strcmp(text, "c") && bNumbered) {
                    if (offset < 16)
                        return modifier | offset | 0x20000000;
                } else if (!strcmp(text, "t") && bNumbered) {
                    if (offset < 8)
                        return modifier | offset | 0x30000000;
                }
            } else {
                if (!strcmp(text, "oPos") && !bNumbered) {
                    return 0x40000000;
                } else if (!strcmp(text, "oPts") && !bNumbered) {
                    return 0x40000002;
                } else if (!strcmp(text, "oFog") && !bNumbered) {
                    return 0x40000001;
                } else if (!strcmp(text, "v") && bNumbered) {
                    if (offset < 16)
                        return offset | 0x10000000;
                } else if (!strcmp(text, "r") && bNumbered) {
                    if (offset < 12)
                        return offset;
                } else if (!strcmp(text, "c") && bNumbered) {
                    return offset | 0x20000000;
                } else if (!strcmp(text, "a") && bNumbered) {
                    if (offset < 1)
                        return offset | 0x30000000;
                } else if (!strcmp(text, "oD") && bNumbered) {
                    if (offset < 2)
                        return offset | 0x50000000;
                } else if (!strcmp(text, "oT") && bNumbered) {
                    if (offset < 8)
                        return offset | 0x60000000;
                }
            }
            *digits = saved;
        } else {
            if (bPixelShader) {
                if (!strcmp(text, "c") && !bNumbered) {
                    if ((offset & 0xfff) < 16)
                        return modifier | offset | 0x20000000;
                }
            } else {
                if (!strcmp(text, "c") && !bNumbered)
                    return offset | 0x20000000;
            }
        }
    }

    if (!bIndexed)
        Error(this, "invalid register '%s'", text);
    else if (offset & 0x2000)
        Error(this, "invalid register '%s[a0.x + %d]'", text, offset & 0xfff);
    else
        Error(this, "invalid register '%s[%d]'", text, offset & 0xfff);
    bError = 1;
    return 0;
}

/* CShaderAssembler::DefineConstant */
void CShaderAssembler::DefineConstant(DWORD reg, const DWORD *values)
{
    if ((reg & 0x70000000) != 0x20000000) {
        Error(this, "invalid constant");
        bError = 1;
        return;
    }
    if (reg & 0x2000) {
        Error(this, "invalid constant");
        bError = 1;
        return;
    }

    if (bPixelShader) {
        ConstantsSize += 24;
        Constants.Push(0x51);
        Constants.Push(reg | 0x000f0000);
    } else {
        ConstantsSize += 20;
        Constants.Push((reg & 0xfff) | 0x82000000);
    }
    Constants.Push(values[0]);
    Constants.Push(values[1]);
    Constants.Push(values[2]);
    Constants.Push(values[3]);
}

/* A comment token carries the number of DWORDs that follow it. */
#define COMMENT_TOKEN(Count) ((((Count) << 16) & 0x7fff0000) | 0xfffe)

/* CShaderAssembler::EmitSource */
void CShaderAssembler::EmitSource()
{
    if (bDebug) {
        const char *text = Source;
        UINT size = SourceEnd - Source;

        Code.Push(COMMENT_TOKEN((size + 3) / 4 + 1));
        Code.Push('TXET');
        CodeSize += 8;
        while (size >= 4) {
            Code.Push(*reinterpret_cast<const DWORD *>(text));
            CodeSize += 4;
            text += 4;
            size -= 4;
        }
        if (size) {
            DWORD last = 0;
            memcpy(&last, text, size);
            Code.Push(last);
            CodeSize += 4;
        }
        if (size == 4) {
            Code.Push(0);
            CodeSize += 4;
        }
    }
}

/* CShaderAssembler::EmitLine */
void CShaderAssembler::EmitLine()
{
    if (!bDebug) {
        LastLine = Line;
        return;
    }

    if (strcmp(LastFile, File)) {
        const char *text = File;
        UINT size = strlen(File) + 1;

        Code.Push(COMMENT_TOKEN((size + 3) / 4 + 1));
        Code.Push('ELIF');
        CodeSize += 8;
        while (size >= 4) {
            Code.Push(*reinterpret_cast<const DWORD *>(text));
            CodeSize += 4;
            text += 4;
            size -= 4;
        }
        if (size) {
            DWORD last = 0;
            memcpy(&last, text, size);
            Code.Push(last);
            CodeSize += 4;
        }
        strcpy(LastFile, File);
    }

    if (LastLine != Line) {
        Code.Push(COMMENT_TOKEN(2));
        Code.Push('ENIL');
        Code.Push(Line);
        CodeSize += 12;
        LastLine = Line;
    }
}

enum {
    MODIFIER_MASK = 0x0f000000,
    INTERNAL_ERROR_LINE = 859 /* the original prints its own __LINE__ here */
};

/* CShaderAssembler::Production -- semantic action of one grammar rule */
void CShaderAssembler::Production(DWORD rule)
{
    char *text;
    DWORD number;
    DWORD opcode, modifiers;
    DWORD reg, source, source2, source3;
    DWORD values[4];
    float value;

    switch (rule) {
    case 4:
        Numbers.Pop(&source);
        Numbers.Pop(&reg);
        if ((reg | source) & 0xffffff00) {
            Error(this, "invalid version");
            break;
        }
        bPixelShader = 0;
        Version = 0xfffe0000 | (reg << 8) | source;
        break;
    case 5:
        Numbers.Pop(&source);
        Numbers.Pop(&reg);
        if ((reg | source) & 0xffffff00) {
            Error(this, "invalid version");
            break;
        }
        bPixelShader = 1;
        Version = 0xffff0000 | (reg << 8) | source;
        break;
    case 10:
        Registers.Pop(&reg);
        Floats.Pop(&values[3]);
        Floats.Pop(&values[2]);
        Floats.Pop(&values[1]);
        Floats.Pop(&values[0]);
        DefineConstant(reg, values);
        break;
    case 13:
        Opcodes.Pop(&modifiers);
        Opcodes.Pop(&opcode);
        Code.Push(opcode);
        CodeSize += 4;
        break;
    case 14:
        Registers.Pop(&reg);
        Opcodes.Pop(&modifiers);
        Opcodes.Pop(&opcode);
        Code.Push(opcode);
        Code.Push(modifiers | reg);
        CodeSize += 8;
        break;
    case 15:
        Registers.Pop(&source);
        Registers.Pop(&reg);
        Opcodes.Pop(&modifiers);
        Opcodes.Pop(&opcode);
        Code.Push(opcode);
        Code.Push(modifiers | reg);
        Code.Push(source);
        CodeSize += 12;
        break;
    case 16:
        Registers.Pop(&source2);
        Registers.Pop(&source);
        Registers.Pop(&reg);
        Opcodes.Pop(&modifiers);
        Opcodes.Pop(&opcode);
        /* A vertex shader has no sub: it becomes an add of the negated operand. */
        if (!bPixelShader && (opcode & 0xffff) == 3) {
            opcode = (opcode & 0xffff0000) | 2;
            source2 ^= 0x01000000;
        }
        Code.Push(opcode);
        Code.Push(modifiers | reg);
        Code.Push(source);
        Code.Push(source2);
        CodeSize += 16;
        break;
    case 17:
        Registers.Pop(&source3);
        Registers.Pop(&source2);
        Registers.Pop(&source);
        Registers.Pop(&reg);
        Opcodes.Pop(&modifiers);
        Opcodes.Pop(&opcode);
        Code.Push(opcode);
        Code.Push(modifiers | reg);
        Code.Push(source);
        Code.Push(source2);
        Code.Push(source3);
        CodeSize += 20;
        break;
    case 18:
        Registers.Pop(&reg);
        reg |= 0x000f0000;
        Registers.Push(reg);
        break;
    case 19:
        Strings.Pop(&text);
        Registers.Pop(&reg);
        reg = (reg & 0xfff0ffff) | GetWriteMask(text);
        Registers.Push(reg);
        delete[] text;
        break;
    case 20:
        Registers.Pop(&reg);
        Registers.Push(reg);
        break;
    case 21:
        Registers.Pop(&reg);
        switch (reg & MODIFIER_MASK) {
        case 0x00000000:
            reg = (reg & ~MODIFIER_MASK) | 0x01000000;
            break;
        case 0x02000000:
            reg = (reg & ~MODIFIER_MASK) | 0x03000000;
            break;
        case 0x04000000:
            reg = (reg & ~MODIFIER_MASK) | 0x05000000;
            break;
        case 0x07000000:
            reg = (reg & ~MODIFIER_MASK) | 0x08000000;
            break;
        case 0x09000000:
        case 0x0a000000:
            Error(this, "Negate and divide modifiers cannot be combined.");
            break;
        }
        Registers.Push(reg);
        break;
    case 22:
        Numbers.Pop(&number);
        Registers.Pop(&reg);
        if (!bPixelShader)
            Error(this, "complement not supported in vertex shaders");
        else if (reg & MODIFIER_MASK)
            Error(this, "complement cannot be used with other modifiers");
        reg = (reg & ~MODIFIER_MASK) | 0x06000000;
        Registers.Push(reg);
        break;
    case 23:
        Registers.Pop(&reg);
        Registers.Push((reg & 0xff00ffff) | 0x00e40000);
        break;
    case 24:
        Strings.Pop(&text);
        Registers.Pop(&reg);
        Registers.Push((reg & 0xff00ffff) | GetSwizzle(text));
        delete[] text;
        break;
    case 25:
        Strings.Pop(&text);
        Registers.Push(GetRegister(text, 0, 0) | 0x80000000);
        delete[] text;
        break;
    case 26:
        Strings.Pop(&text);
        Registers.Pop(&number);
        Registers.Push(GetRegister(text, number, 1) | 0x80000000);
        delete[] text;
        break;
    case 27:
        Registers.Pop(&number);
        if (bPixelShader)
            Error(this, "syntax error");
        else if (number != 0xb0000000)
            Error(this, "illegal register in index expression");
        Registers.Push(0x2000);
        break;
    case 28:
        Numbers.Pop(&number);
        Registers.Push(number & 0xfff);
        break;
    case 29:
        Registers.Pop(&reg);
        Registers.Pop(&number);
        if (bPixelShader)
            Error(this, "syntax error");
        else if (number != 0xb0000000)
            Error(this, "illegal register in index expression");
        else if (reg & 0x2000)
            Error(this, "a0.x can only appear once in an index expression");
        Registers.Push(reg | 0x2000);
        break;
    case 30:
        Numbers.Pop(&number);
        Registers.Pop(&reg);
        Registers.Push((reg & 0xfffff000) | ((reg + number) & 0xfff));
        break;
    case 31:
    case 33:
    case 35:
    case 37:
    case 39:
        Opcodes.Push(Opcode);
        Opcodes.Push(OpcodeModifiers);
        EmitLine();
        break;
    case 32:
    case 34:
    case 36:
    case 38:
    case 40:
        Opcodes.Push(Opcode | 0x40000000);
        Opcodes.Push(OpcodeModifiers);
        EmitLine();
        break;
    case 41:
    case 42:
        Numbers.Pop(&number);
        value = (float)number;
        Floats.Push(*(DWORD *)&value);
        break;
    case 43:
        Numbers.Pop(&number);
        value = -(float)number;
        Floats.Push(*(DWORD *)&value);
        break;
    case 46:
        Floats.Pop((DWORD *)&value);
        value = -value;
        Floats.Push(*(DWORD *)&value);
        break;
    case 47:
        Strings.Push(Token);
        break;
    case 48:
        Numbers.Push(atoi(Token));
        break;
    case 49:
        sscanf(Token, "%f", &value);
        Floats.Push(*(DWORD *)&value);
        break;
    }

    if (FAILED(Strings.GetLastError()) || FAILED(Numbers.GetLastError())
        || FAILED(Registers.GetLastError()) || FAILED(Code.GetLastError())
        || FAILED(Floats.GetLastError()))
        Error(this, "Internal assembler error! %d", INTERNAL_ERROR_LINE);
}

/* The parser below is what Berkeley yacc generates: its tables, its variables and its driver. */
#define YYERRCODE 256
#define YYFINAL 3
#define YYTABLESIZE 263

inline int yylex()
{
    return GShaderAssembler->Lex();
}

/* yyparse */
int yyparse()
{
    int yym, yyn, yystate;

    yynerrs = 0;
    yyerrflag = 0;
    yychar = -1;
    yyssp = yyss;
    yyvsp = yyvs;
    *yyssp = yystate = 0;

yyloop:
    if ((yyn = yydefred[yystate]) != 0)
        goto yyreduce;
    if (yychar < 0) {
        if ((yychar = yylex()) < 0)
            yychar = 0;
    }
    if ((yyn = yysindex[yystate]) != 0 && (yyn += yychar) >= 0
        && yyn <= YYTABLESIZE && yycheck[yyn] == yychar) {
        if (yyssp >= yyss + YYSTACKSIZE - 1)
            goto yyoverflow;
        *++yyssp = yystate = yytable[yyn];
        *++yyvsp = yylval;
        yychar = -1;
        if (yyerrflag > 0)
            --yyerrflag;
        goto yyloop;
    }
    if ((yyn = yyrindex[yystate]) != 0 && (yyn += yychar) >= 0
        && yyn <= YYTABLESIZE && yycheck[yyn] == yychar) {
        yyn = yytable[yyn];
        goto yyreduce;
    }
    if (yyerrflag)
        goto yyinrecovery;
    CShaderAssembler::Error(GShaderAssembler, "syntax error");
    ++yynerrs;
yyinrecovery:
    if (yyerrflag < 3) {
        yyerrflag = 3;
        for (;;) {
            if ((yyn = yysindex[*yyssp]) != 0 && (yyn += YYERRCODE) >= 0
                && yyn <= YYTABLESIZE && yycheck[yyn] == YYERRCODE) {
                if (yyssp >= yyss + YYSTACKSIZE - 1)
                    goto yyoverflow;
                *++yyssp = yystate = yytable[yyn];
                *++yyvsp = yylval;
                goto yyloop;
            } else {
                if (yyssp <= yyss)
                    goto yyabort;
                --yyssp;
                --yyvsp;
            }
        }
    } else {
        if (yychar == 0)
            goto yyabort;
        yychar = -1;
        goto yyloop;
    }
yyreduce:
    yym = yylen[yyn];
    yyval = yyvsp[1 - yym];
    switch (yyn) {
    case 1:
        GShaderAssembler->Production(0);
        break;
    case 2:
        GShaderAssembler->Production(1);
        break;
    case 3:
        GShaderAssembler->Production(4);
        break;
    case 4:
        GShaderAssembler->Production(5);
        break;
    case 5:
        GShaderAssembler->Production(6);
        break;
    case 6:
        GShaderAssembler->Production(7);
        break;
    case 7:
        GShaderAssembler->Production(8);
        break;
    case 8:
        GShaderAssembler->Production(9);
        break;
    case 9:
        GShaderAssembler->Production(10);
        break;
    case 10:
        GShaderAssembler->Production(11);
        break;
    case 11:
        GShaderAssembler->Production(12);
        break;
    case 12:
        GShaderAssembler->Production(13);
        break;
    case 13:
        GShaderAssembler->Production(14);
        break;
    case 14:
        GShaderAssembler->Production(15);
        break;
    case 15:
        GShaderAssembler->Production(16);
        break;
    case 16:
        GShaderAssembler->Production(17);
        break;
    case 17:
        GShaderAssembler->Production(18);
        break;
    case 18:
        GShaderAssembler->Production(19);
        break;
    case 19:
        GShaderAssembler->Production(20);
        break;
    case 20:
        GShaderAssembler->Production(21);
        break;
    case 21:
        GShaderAssembler->Production(22);
        break;
    case 22:
        GShaderAssembler->Production(23);
        break;
    case 23:
        GShaderAssembler->Production(24);
        break;
    case 24:
        GShaderAssembler->Production(25);
        break;
    case 25:
        GShaderAssembler->Production(26);
        break;
    case 26:
        GShaderAssembler->Production(27);
        break;
    case 27:
        GShaderAssembler->Production(28);
        break;
    case 28:
        GShaderAssembler->Production(29);
        break;
    case 29:
        GShaderAssembler->Production(30);
        break;
    case 30:
        GShaderAssembler->Production(31);
        break;
    case 31:
        GShaderAssembler->Production(32);
        break;
    case 32:
        GShaderAssembler->Production(33);
        break;
    case 33:
        GShaderAssembler->Production(34);
        break;
    case 34:
        GShaderAssembler->Production(35);
        break;
    case 35:
        GShaderAssembler->Production(36);
        break;
    case 36:
        GShaderAssembler->Production(37);
        break;
    case 37:
        GShaderAssembler->Production(38);
        break;
    case 38:
        GShaderAssembler->Production(39);
        break;
    case 39:
        GShaderAssembler->Production(40);
        break;
    case 40:
        GShaderAssembler->Production(41);
        break;
    case 41:
        GShaderAssembler->Production(42);
        break;
    case 42:
        GShaderAssembler->Production(43);
        break;
    case 43:
        GShaderAssembler->Production(44);
        break;
    case 44:
        GShaderAssembler->Production(45);
        break;
    case 45:
        GShaderAssembler->Production(46);
        break;
    case 46:
        GShaderAssembler->Production(47);
        break;
    case 47:
        GShaderAssembler->Production(48);
        break;
    case 48:
        GShaderAssembler->Production(49);
        break;
    }
    yyssp -= yym;
    yystate = *yyssp;
    yyvsp -= yym;
    yym = yylhs[yyn];
    if (yystate == 0 && yym == 0) {
        yystate = YYFINAL;
        *++yyssp = YYFINAL;
        *++yyvsp = yyval;
        if (yychar < 0) {
            if ((yychar = yylex()) < 0)
                yychar = 0;
        }
        if (yychar == 0)
            goto yyaccept;
        goto yyloop;
    }
    if ((yyn = yygindex[yym]) != 0 && (yyn += yystate) >= 0
        && yyn <= YYTABLESIZE && yycheck[yyn] == yystate)
        yystate = yytable[yyn];
    else
        yystate = yydgoto[yym];
    if (yyssp >= yyss + YYSTACKSIZE - 1)
        goto yyoverflow;
    *++yyssp = yystate;
    *++yyvsp = yyval;
    goto yyloop;
yyoverflow:
    CShaderAssembler::Error(GShaderAssembler, "yacc stack overflow");
yyabort:
    return 1;
yyaccept:
    return 0;
}

extern "C" {
__declspec(dllimport) HMODULE __stdcall GetModuleHandleA(LPCSTR name);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(LPCSTR name);
__declspec(dllimport) int (__stdcall *__stdcall GetProcAddress(HMODULE module, LPCSTR name))();
__declspec(dllimport) HANDLE __stdcall GetProcessHeap();
__declspec(dllimport) BOOL __stdcall HeapFree(HANDLE heap, DWORD flags, LPVOID memory);
}

typedef HRESULT (__stdcall *VALIDATE_PIXEL_SHADER)(
    const DWORD *code, const void *caps, BOOL bErrors, char **errors);
typedef HRESULT (__stdcall *VALIDATE_VERTEX_SHADER)(const DWORD *code,
    const DWORD *declaration, const void *caps, BOOL bErrors, char **errors);

enum {
    ASSEMBLE_DEBUG = 1,
    ASSEMBLE_SKIP_VALIDATION = 2
};

static const HRESULT D3DERR_INVALIDCALL = (HRESULT)0x8876086cL;
static const HRESULT D3DXERR_INVALIDDATA = (HRESULT)0x88760b59L;

/* CShaderAssembler::Assemble */
HRESULT CShaderAssembler::Assemble(const char *source, UINT sourceSize, const char *file,
    DWORD line, DWORD flags, ID3DXBuffer **constants, ID3DXBuffer **compiled,
    ID3DXBuffer **errors)
{
    HRESULT hr;
    CD3DXBuffer *code;

    if (constants)
        *constants = 0;
    if (compiled)
        *compiled = 0;
    if (errors)
        *errors = 0;
    if (!source || !sourceSize)
        return D3DERR_INVALIDCALL;

    Source = source;
    LineStart = source;
    Cursor = source;
    SourceEnd = source + sourceSize;
    Line = line ? line : 1;
    bDebug = flags & ASSEMBLE_DEBUG;
    bPixelShader = 0;
    Version = 0;
    if (file) {
        strcpy(File, file);
    } else {
        File[0] = 0;
        EmitSource();
    }
    LastFile[0] = 0;
    LastLine = 0;

    char *locale = _strdup(setlocale(LC_NUMERIC, 0));
    if (!locale || strcmp(locale, "C"))
        setlocale(LC_NUMERIC, "C");
    if (yyparse())
        bError = 1;
    if (locale) {
        if (strcmp(locale, "C"))
            setlocale(LC_NUMERIC, locale);
        free(locale);
    }

    if (!bError && constants && !bPixelShader) {
        CD3DXBuffer *buffer = new CD3DXBuffer;
        if (!buffer)
            return E_OUTOFMEMORY;
        hr = buffer->Init(ConstantsSize);
        if (FAILED(hr)) {
            delete buffer;
            return E_OUTOFMEMORY;
        }
        BYTE *data = (BYTE *)buffer->GetBufferPointer();
        while (ConstantsSize) {
            ConstantsSize -= 4;
            Constants.Pop((DWORD *)(data + ConstantsSize));
        }
        *constants = buffer;
    }

    if (!bError && compiled) {
        char version[] = "D3DX8 Shader Assembler Version 0.91";
        UINT size = CodeSize + 48;
        if (bPixelShader)
            size += ConstantsSize;
        CD3DXBuffer *buffer = new CD3DXBuffer;
        code = buffer;
        if (!buffer)
            return E_OUTOFMEMORY;
        hr = buffer->Init(size);
        if (FAILED(hr)) {
            delete buffer;
            return E_OUTOFMEMORY;
        }

        DWORD *data = (DWORD *)buffer->GetBufferPointer();
        data[0] = Version;
        data[1] = COMMENT_TOKEN(sizeof(version) / sizeof(DWORD));
        memset(data + 2, 0, sizeof(version));
        memcpy(data + 2, version, sizeof(version));
        DWORD *dataEnd = (DWORD *)((BYTE *)data + size);
        dataEnd[-1] = 0xffff;
        DWORD *end = dataEnd - 2;
        while (CodeSize) {
            Code.Pop(end);
            CodeSize -= 4;
            end--;
        }
        if (bPixelShader) {
            while (ConstantsSize) {
                Constants.Pop(end);
                end--;
                ConstantsSize -= 4;
            }
        }
        *compiled = buffer;
    }

    if (!bError && !(flags & ASSEMBLE_SKIP_VALIDATION)) {
        HMODULE module = GetModuleHandleA("d3d8.dll");
        if (!module)
            module = LoadLibraryA("d3d8.dll");
        if (module) {
            char *text = 0;
            char **result = errors ? &text : 0;
            BOOL bErrors = errors != 0;
            if (bPixelShader) {
                VALIDATE_PIXEL_SHADER validate =
                    (VALIDATE_PIXEL_SHADER)GetProcAddress(module, "ValidatePixelShader");
                if (validate)
                    hr = validate((DWORD *)code->GetBufferPointer(), 0, bErrors, result);
            } else {
                VALIDATE_VERTEX_SHADER validate =
                    (VALIDATE_VERTEX_SHADER)GetProcAddress(module, "ValidateVertexShader");
                if (validate)
                    hr = validate((DWORD *)code->GetBufferPointer(), 0, 0, bErrors, result);
            }
            if (FAILED(hr))
                bError = 1;
            if (text) {
                Errors.Push(text);
                ErrorCount++;
                HeapFree(GetProcessHeap(), 0, text);
            }
        }
    }

    if (ErrorCount && errors) {
        hr = Errors.GenerateStringBuffer(errors);
        if (FAILED(hr))
            return hr;
    }
    return bError ? D3DXERR_INVALIDDATA : S_OK;
}
