// assembler_grammar.h -- the tables and the state of the grammar of the shader assembly language
//
// The error text "yacc stack overflow" shows that a yacc program made the tables. All names are
// invented; what each table is for was read from the way the parser uses it.
#ifndef CAMPAIGN_LIB_D3DX_ASSEMBLER_GRAMMAR_H
#define CAMPAIGN_LIB_D3DX_ASSEMBLER_GRAMMAR_H

#include "shader_assembler.h"

enum AssemblerLimits {
    ASSEMBLER_LAST_ENTRY = 0x127,   // the last place in the packed tables
    ASSEMBLER_STACK_SIZE = 500,
    ASSEMBLER_FINAL_STATE = 16,
    ASSEMBLER_ERROR_SYMBOL = 256
};

extern const short AssemblerLeftSides[];        // 0x111d8fa8: by rule
extern const short AssemblerLengths[];          // 0x111d9028: by rule, its number of symbols
extern const short AssemblerDefaultRules[];     // 0x111d90a8: by state, the rule that needs no look
extern const short AssemblerDefaultGotos[];     // 0x111d91b0: by left side
extern const short AssemblerShifts[];           // 0x111d91f0: by state, where its shifts start
extern const short AssemblerReductions[];       // 0x111d92f8: by state, where its reductions start
extern const short AssemblerGotos[];            // 0x111d9400: by left side
extern const short AssemblerTable[];            // 0x111d9440: the packed new states and rules
extern const short AssemblerCheck[];            // 0x111d9690: the symbol or state of each entry

extern int AssemblerValues[ASSEMBLER_STACK_SIZE];    // 0x11329d00
extern short AssemblerStates[ASSEMBLER_STACK_SIZE];  // 0x1132a4d0
extern int AssemblerSymbolValue;                // 0x1132a8b8
extern int AssemblerRuleValue;                  // 0x1132a8bc
extern int *AssemblerValueTop;                  // 0x1132a8c0
extern short *AssemblerStateTop;                // 0x1132a8c4
extern int AssemblerLookahead;                  // 0x1132a8c8: -1 when the next one is not read yet
extern int AssemblerErrorDepth;                 // 0x1132a8cc: symbols until errors count again
extern int AssemblerErrorCount;                 // 0x1132a8d0
extern CShaderAssembler *ParsedAssembler;       // 0x1132a8d8

int ParseAssembly();                            // 0x689087

#endif // CAMPAIGN_LIB_D3DX_ASSEMBLER_GRAMMAR_H
