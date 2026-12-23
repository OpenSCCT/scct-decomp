/* versus_d3dx_shader_assembler.h -- D3DX8 shader assembler: its stacks and its one class */

#ifndef VERSUS_D3DX_SHADER_ASSEMBLER_H
#define VERSUS_D3DX_SHADER_ASSEMBLER_H

#include "d3dx_buffer.h"
#include "windows_dispatch_types.h"

/* Growing stack of DWORDs (cd3dxstack.obj). */
class CD3DXDwStack {
public:
    CD3DXDwStack();
    ~CD3DXDwStack();
    HRESULT Push(DWORD value);
    HRESULT Pop(DWORD *value);
    HRESULT GetLastError();

private:
    DWORD *values;
    unsigned int count;
    unsigned int capacity;
    HRESULT error;
};

/* Growing stack of strings it owns (cd3dxstack.obj). */
class CD3DXSzStack {
public:
    CD3DXSzStack();
    ~CD3DXSzStack();
    HRESULT Push(char *value);
    HRESULT Pop(char **value);
    HRESULT GetLastError();
    HRESULT GenerateStringBuffer(ID3DXBuffer **buffer);

private:
    char **values;
    unsigned int count;
    unsigned int capacity;
    HRESULT error;
    unsigned int totalLength;
};

/* Tokens the lexer hands to the parser. The numbers are the generated parser's. */
enum ShaderToken {
    TOKEN_VERTEX_SHADER = 257,
    TOKEN_PIXEL_SHADER,
    TOKEN_DEF,
    TOKEN_OPCODE_0,
    TOKEN_OPCODE_1,
    TOKEN_OPCODE_2,
    TOKEN_OPCODE_3,
    TOKEN_OPCODE_4,
    TOKEN_IDENTIFIER,
    TOKEN_NUMBER,
    TOKEN_FLOAT,
    TOKEN_END
};

/* The assembler: lexer, semantic actions of the yacc parser and the output streams. The class and
   its member names are invented; only its behaviour and its messages are known. */
class CShaderAssembler {
public:
    CShaderAssembler();
    ~CShaderAssembler();
    static void Error(CShaderAssembler *assembler, const char *format, ...);
    BOOL LookUpOpcode(const char *name, DWORD &opcode, int &token);
    int DecodeOpcode();
    DWORD GetWriteMask(const char *text);
    DWORD GetSwizzle(const char *text);
    DWORD GetRegister(char *text, DWORD offset, BOOL bIndexed);
    void DefineConstant(DWORD reg, const DWORD *values);
    void EmitSource();
    void EmitLine();
    int Lex();
    void Production(DWORD rule);
    HRESULT Assemble(const char *source, UINT sourceSize, const char *file, DWORD line,
        DWORD flags, ID3DXBuffer **constants, ID3DXBuffer **compiled, ID3DXBuffer **errors);

private:
    CD3DXSzStack Strings;
    CD3DXDwStack Numbers;
    CD3DXDwStack Floats;
    CD3DXDwStack Registers;
    CD3DXDwStack Opcodes;
    CD3DXDwStack Constants;
    CD3DXDwStack Code;
    CD3DXSzStack Errors;
    BOOL bError;
    DWORD ConstantsSize;
    DWORD CodeSize;
    DWORD ErrorCount;
    DWORD unk_98;
    BOOL bPixelShader;
    BOOL bDebug;
    DWORD Version;
    const char *Source;
    const char *LineStart;
    const char *Cursor;
    const char *SourceEnd;
    char Token[256];
    DWORD Opcode;
    DWORD OpcodeModifiers;
    DWORD Line;
    char File[256];
    DWORD LastLine;
    char LastFile[256];
};

extern CShaderAssembler *GShaderAssembler;

/* The parser's tables and variables, defined in versus_d3dx_shader_parser_data.cpp. */
#define YYSTACKSIZE 500
extern short yylhs[], yylen[], yydefred[], yydgoto[], yysindex[];
extern short yyrindex[], yygindex[], yytable[], yycheck[];
extern int yynerrs;
extern int yyerrflag;
extern int yychar;
extern short *yyssp;
extern int *yyvsp;
extern int yyval;
extern int yylval;
extern short yyss[YYSTACKSIZE];
extern int yyvs[YYSTACKSIZE];

#endif
