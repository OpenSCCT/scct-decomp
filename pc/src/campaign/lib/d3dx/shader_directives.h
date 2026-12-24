// shader_directives.h -- the tables and the state of the grammar of the preprocessor directives
//
// The error text "yacc stack overflow" shows that a yacc program made the tables. All names are
// invented; what each table is for was read from the way the parser uses it.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_DIRECTIVES_H
#define CAMPAIGN_LIB_D3DX_SHADER_DIRECTIVES_H

#include "shader_tokenizer.h"

enum DirectiveLimits {
    DIRECTIVE_LAST_ENTRY = 0x171,   // the last place in the packed tables
    DIRECTIVE_STACK_SIZE = 500,
    DIRECTIVE_FINAL_STATE = 15,
    DIRECTIVE_ERROR_SYMBOL = 256
};

extern const short DirectiveLeftSides[];        // 0x111d86f8: by rule
extern const short DirectiveLengths[];          // 0x111d8758: by rule, its number of symbols
extern const short DirectiveDefaultRules[];     // 0x111d87b8: by state, the rule that needs no look
extern const short DirectiveDefaultGotos[];     // 0x111d8858: by left side
extern const short DirectiveShifts[];           // 0x111d8878: by state, where its shifts start
extern const short DirectiveReductions[];       // 0x111d8918: by state, where its reductions start
extern const short DirectiveGotos[];            // 0x111d89b8: by left side
extern const short DirectiveTable[];            // 0x111d89d8: the packed new states and rules
extern const short DirectiveCheck[];            // 0x111d8cc0: the symbol or state of each entry

extern int DirectiveValues[DIRECTIVE_STACK_SIZE];    // 0x11329120
extern short DirectiveStates[DIRECTIVE_STACK_SIZE];  // 0x113298f0
extern int DirectiveSymbolValue;                // 0x11329cd8
extern int DirectiveRuleValue;                  // 0x11329cdc
extern int *DirectiveValueTop;                  // 0x11329ce0
extern short *DirectiveStateTop;                // 0x11329ce4
extern int DirectiveLookahead;                  // 0x11329ce8: -1 when the next one is not read yet
extern int DirectiveErrorDepth;                 // 0x11329cec: symbols until errors count again
extern int DirectiveErrorCount;                 // 0x11329cf0
extern CShaderTokenizer *DirectiveTokenizer;    // 0x11329cf8

int ParseDirective();                           // 0x684494

#endif // CAMPAIGN_LIB_D3DX_SHADER_DIRECTIVES_H
