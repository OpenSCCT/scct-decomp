// shader_directives.cpp -- runs the grammar of the preprocessor directives
//
// The names are invented. The rules themselves are in CShaderTokenizer::Production.
#include <stddef.h>
#include "shader_directives.h"

// Parses one directive. Returns 0 when the grammar accepts it and 1 when it gives up. Invented
// name.
int ParseDirective()
{
    int length;
    int entry;
    int state;
    DirectiveErrorCount = 0;
    DirectiveErrorDepth = 0;
    DirectiveLookahead = -1;
    DirectiveStateTop = DirectiveStates;
    DirectiveValueTop = DirectiveValues;
    *DirectiveStateTop = state = 0;
next:
    entry = DirectiveDefaultRules[state];
    if (entry != 0) {
        goto reduce;
    }
    if (DirectiveLookahead < 0) {
        DirectiveLookahead = DirectiveTokenizer->NextSymbol();
        if (DirectiveLookahead < 0) {
            DirectiveLookahead = 0;
        }
    }
    entry = DirectiveShifts[state];
    if (entry != 0 && (entry += DirectiveLookahead) >= 0 && entry <= DIRECTIVE_LAST_ENTRY
        && DirectiveCheck[entry] == DirectiveLookahead) {
        if (DirectiveStateTop >= DirectiveStates + DIRECTIVE_STACK_SIZE - 1) {
            goto overflow;
        }
        *++DirectiveStateTop = state = DirectiveTable[entry];
        *++DirectiveValueTop = DirectiveSymbolValue;
        DirectiveLookahead = -1;
        if (DirectiveErrorDepth > 0) {
            DirectiveErrorDepth--;
        }
        goto next;
    }
    entry = DirectiveReductions[state];
    if (entry != 0 && (entry += DirectiveLookahead) >= 0 && entry <= DIRECTIVE_LAST_ENTRY
        && DirectiveCheck[entry] == DirectiveLookahead) {
        entry = DirectiveTable[entry];
        goto reduce;
    }
    if (DirectiveErrorDepth == 0) {
        SyntaxError(DirectiveTokenizer, "syntax error");
        DirectiveErrorCount++;
    }
    if (DirectiveErrorDepth < 3) {
        DirectiveErrorDepth = 3;
        for (;;) {
            entry = DirectiveShifts[*DirectiveStateTop];
            if (entry != 0 && (entry += DIRECTIVE_ERROR_SYMBOL) >= 0
                && entry <= DIRECTIVE_LAST_ENTRY && DirectiveCheck[entry]
                    == DIRECTIVE_ERROR_SYMBOL) {
                if (DirectiveStateTop >= DirectiveStates + DIRECTIVE_STACK_SIZE - 1) {
                    goto overflow;
                }
                *++DirectiveStateTop = state = DirectiveTable[entry];
                *++DirectiveValueTop = DirectiveSymbolValue;
                goto next;
            }
            if (DirectiveStateTop <= DirectiveStates) {
                goto fail;
            }
            DirectiveStateTop--;
            DirectiveValueTop--;
        }
    }
    if (DirectiveLookahead == 0) {
        goto fail;
    }
    DirectiveLookahead = -1;
    goto next;
reduce:
    length = DirectiveLengths[entry];
    DirectiveRuleValue = DirectiveValueTop[1 - length];
    switch (entry) {
    case 1:
        DirectiveTokenizer->Production(0, 1);
        break;
    case 2:
        DirectiveTokenizer->Production(1, 1);
        break;
    case 3:
        DirectiveTokenizer->Production(2, 1);
        break;
    case 4:
        DirectiveTokenizer->Production(3, 2);
        break;
    case 5:
        DirectiveTokenizer->Production(4, 0);
        break;
    case 6:
        DirectiveTokenizer->Production(5, 0);
        break;
    case 7:
        DirectiveTokenizer->Production(6, 1);
        break;
    case 8:
        DirectiveTokenizer->Production(7, 1);
        break;
    case 9:
        DirectiveTokenizer->Production(8, 1);
        break;
    case 10:
        DirectiveTokenizer->Production(9, 1);
        break;
    case 11:
        DirectiveTokenizer->Production(10, 0);
        break;
    case 12:
        DirectiveTokenizer->Production(11, 0);
        break;
    case 13:
        DirectiveTokenizer->Production(12, 0);
        break;
    case 14:
        DirectiveTokenizer->Production(13, 0);
        break;
    case 15:
        DirectiveTokenizer->Production(14, 0);
        break;
    case 16:
        DirectiveTokenizer->Production(15, 1);
        break;
    case 17:
        DirectiveTokenizer->Production(16, 1);
        break;
    case 18:
        DirectiveTokenizer->Production(17, 1);
        break;
    case 19:
        DirectiveTokenizer->Production(18, 1);
        break;
    case 20:
        DirectiveTokenizer->Production(19, 1);
        break;
    case 21:
        DirectiveTokenizer->Production(20, 1);
        break;
    case 22:
        DirectiveTokenizer->Production(21, 1);
        break;
    case 23:
        DirectiveTokenizer->Production(22, 1);
        break;
    case 24:
        DirectiveTokenizer->Production(23, 1);
        break;
    case 25:
        DirectiveTokenizer->Production(24, 2);
        break;
    case 26:
        DirectiveTokenizer->Production(25, 2);
        break;
    case 27:
        DirectiveTokenizer->Production(26, 1);
        break;
    case 28:
        DirectiveTokenizer->Production(27, 2);
        break;
    case 29:
        DirectiveTokenizer->Production(28, 2);
        break;
    case 30:
        DirectiveTokenizer->Production(29, 1);
        break;
    case 31:
        DirectiveTokenizer->Production(30, 2);
        break;
    case 32:
        DirectiveTokenizer->Production(31, 2);
        break;
    case 33:
        DirectiveTokenizer->Production(32, 2);
        break;
    case 34:
        DirectiveTokenizer->Production(33, 2);
        break;
    case 35:
        DirectiveTokenizer->Production(34, 1);
        break;
    case 36:
        DirectiveTokenizer->Production(35, 2);
        break;
    case 37:
        DirectiveTokenizer->Production(36, 2);
        break;
    case 38:
        DirectiveTokenizer->Production(37, 1);
        break;
    case 39:
        DirectiveTokenizer->Production(38, 2);
        break;
    case 40:
        DirectiveTokenizer->Production(39, 1);
        break;
    case 41:
        DirectiveTokenizer->Production(40, 2);
        break;
    case 42:
        DirectiveTokenizer->Production(41, 1);
        break;
    case 43:
        DirectiveTokenizer->Production(42, 3);
        break;
    case 44:
        DirectiveTokenizer->Production(43, 1);
        break;
    case 45:
        DirectiveTokenizer->Production(44, 0);
        break;
    case 46:
        DirectiveTokenizer->Production(45, 0);
        break;
    case 47:
        DirectiveTokenizer->Production(46, 0);
        break;
    }
    DirectiveStateTop -= length;
    state = *DirectiveStateTop;
    DirectiveValueTop -= length;
    length = DirectiveLeftSides[entry];
    if (state == 0 && length == 0) {
        state = DIRECTIVE_FINAL_STATE;
        *++DirectiveStateTop = DIRECTIVE_FINAL_STATE;
        *++DirectiveValueTop = DirectiveRuleValue;
        if (DirectiveLookahead < 0) {
            DirectiveLookahead = DirectiveTokenizer->NextSymbol();
            if (DirectiveLookahead < 0) {
                DirectiveLookahead = 0;
            }
        }
        if (DirectiveLookahead == 0) {
            goto accept;
        }
        goto next;
    }
    entry = DirectiveGotos[length];
    if (entry != 0 && (entry += state) >= 0 && entry <= DIRECTIVE_LAST_ENTRY
        && DirectiveCheck[entry] == state) {
        state = DirectiveTable[entry];
    } else {
        state = DirectiveDefaultGotos[length];
    }
    if (DirectiveStateTop >= DirectiveStates + DIRECTIVE_STACK_SIZE - 1) {
        goto overflow;
    }
    *++DirectiveStateTop = state;
    *++DirectiveValueTop = DirectiveRuleValue;
    goto next;
overflow:
    SyntaxError(DirectiveTokenizer, "yacc stack overflow");
fail:
    return 1;
accept:
    return 0;
}
