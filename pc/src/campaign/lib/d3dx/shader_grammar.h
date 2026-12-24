// shader_grammar.h -- the tables and the state of the shader grammar
//
// The error text "yacc stack overflow" shows that a yacc program made the tables. All names are
// invented; what each table is for was read from the way the parser uses it.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_GRAMMAR_H
#define CAMPAIGN_LIB_D3DX_SHADER_GRAMMAR_H

#include "shader_parser.h"

enum GrammarLimits {
    GRAMMAR_LAST_ENTRY = 0xd21,  // the last place in the packed tables
    GRAMMAR_STACK_SIZE = 500,
    GRAMMAR_FINAL_STATE = 38,
    GRAMMAR_ERROR_SYMBOL = 256
};

extern const short GrammarLeftSides[];         // 0x111d9e70: by rule
extern const short GrammarLengths[];           // 0x111da0b8: by rule, its number of symbols
extern const short GrammarDefaultRules[];      // 0x111da300: by state, the rule that needs no look
extern const short GrammarDefaultGotos[];      // 0x111da6c0: by left side
extern const short GrammarShifts[];            // 0x111da7a8: by state, where its shifts start
extern const short GrammarReductions[];        // 0x111dab68: by state, where its reductions start
extern const short GrammarGotos[];             // 0x111daf28: by left side
extern const short GrammarTable[];             // 0x111db010: the packed new states and rules
extern const short GrammarCheck[];             // 0x111dca58: the symbol or state of each entry

extern int GrammarValues[GRAMMAR_STACK_SIZE];  // 0x1132a908
extern short GrammarStates[GRAMMAR_STACK_SIZE];  // 0x1132b0d8
extern int GrammarSymbolValue;                 // 0x1132b4c0
extern int GrammarRuleValue;                   // 0x1132b4c4
extern int *GrammarValueTop;                   // 0x1132b4c8
extern short *GrammarStateTop;                 // 0x1132b4cc
extern int GrammarLookahead;                   // 0x1132b4d0: -1 when the next symbol is not read yet
extern int GrammarErrorDepth;                  // 0x1132b4d4: symbols to shift until errors count again
extern int GrammarErrorCount;                  // 0x1132b4d8
extern CShaderParser *GrammarParser;           // 0x1132b4e0

int ParseGrammar();

#endif
