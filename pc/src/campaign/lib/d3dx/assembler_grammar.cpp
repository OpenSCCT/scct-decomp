// assembler_grammar.cpp -- runs the grammar of the shader assembly language
//
// The names are invented. The rules themselves are in CShaderAssembler::Production.
#include <stddef.h>
#include "assembler_grammar.h"

// Parses the instructions of a shader. Returns 0 when the grammar accepts them and 1 when it gives
// up. Invented name.
int ParseAssembly()
{
    int length;
    int entry;
    int state;
    AssemblerErrorCount = 0;
    AssemblerErrorDepth = 0;
    AssemblerLookahead = -1;
    AssemblerStateTop = AssemblerStates;
    AssemblerValueTop = AssemblerValues;
    *AssemblerStateTop = state = 0;
next:
    entry = AssemblerDefaultRules[state];
    if (entry != 0) {
        goto reduce;
    }
    if (AssemblerLookahead < 0) {
        AssemblerLookahead = ParsedAssembler->NextSymbol();
        if (AssemblerLookahead < 0) {
            AssemblerLookahead = 0;
        }
    }
    entry = AssemblerShifts[state];
    if (entry != 0 && (entry += AssemblerLookahead) >= 0 && entry <= ASSEMBLER_LAST_ENTRY
        && AssemblerCheck[entry] == AssemblerLookahead) {
        if (AssemblerStateTop >= AssemblerStates + ASSEMBLER_STACK_SIZE - 1) {
            goto overflow;
        }
        *++AssemblerStateTop = state = AssemblerTable[entry];
        *++AssemblerValueTop = AssemblerSymbolValue;
        AssemblerLookahead = -1;
        if (AssemblerErrorDepth > 0) {
            AssemblerErrorDepth--;
        }
        goto next;
    }
    entry = AssemblerReductions[state];
    if (entry != 0 && (entry += AssemblerLookahead) >= 0 && entry <= ASSEMBLER_LAST_ENTRY
        && AssemblerCheck[entry] == AssemblerLookahead) {
        entry = AssemblerTable[entry];
        goto reduce;
    }
    if (AssemblerErrorDepth == 0) {
        SyntaxError(ParsedAssembler, "syntax error");
        AssemblerErrorCount++;
    }
    if (AssemblerErrorDepth < 3) {
        AssemblerErrorDepth = 3;
        for (;;) {
            entry = AssemblerShifts[*AssemblerStateTop];
            if (entry != 0 && (entry += ASSEMBLER_ERROR_SYMBOL) >= 0
                && entry <= ASSEMBLER_LAST_ENTRY && AssemblerCheck[entry]
                    == ASSEMBLER_ERROR_SYMBOL) {
                if (AssemblerStateTop >= AssemblerStates + ASSEMBLER_STACK_SIZE - 1) {
                    goto overflow;
                }
                *++AssemblerStateTop = state = AssemblerTable[entry];
                *++AssemblerValueTop = AssemblerSymbolValue;
                goto next;
            }
            if (AssemblerStateTop <= AssemblerStates) {
                goto fail;
            }
            AssemblerStateTop--;
            AssemblerValueTop--;
        }
    }
    if (AssemblerLookahead == 0) {
        goto fail;
    }
    AssemblerLookahead = -1;
    goto next;
reduce:
    length = AssemblerLengths[entry];
    AssemblerRuleValue = AssemblerValueTop[1 - length];
    switch (entry) {
    case 1:
        ParsedAssembler->Production(0, 0);
        break;
    case 2:
        ParsedAssembler->Production(1, 1);
        break;
    case 3:
        ParsedAssembler->Production(2, 1);
        break;
    case 4:
        ParsedAssembler->Production(3, 2);
        break;
    case 5:
        ParsedAssembler->Production(4, 1);
        break;
    case 6:
        ParsedAssembler->Production(5, 1);
        break;
    case 7:
        ParsedAssembler->Production(6, 0);
        break;
    case 8:
        ParsedAssembler->Production(7, 1);
        break;
    case 9:
        ParsedAssembler->Production(8, 1);
        break;
    case 10:
        ParsedAssembler->Production(9, 1);
        break;
    case 11:
        ParsedAssembler->Production(10, 1);
        break;
    case 12:
        ParsedAssembler->Production(11, 2);
        break;
    case 13:
        ParsedAssembler->Production(12, 1);
        break;
    case 14:
        ParsedAssembler->Production(13, 2);
        break;
    case 15:
        ParsedAssembler->Production(14, 3);
        break;
    case 16:
        ParsedAssembler->Production(15, 4);
        break;
    case 17:
        ParsedAssembler->Production(16, 5);
        break;
    case 18:
        ParsedAssembler->Production(17, 6);
        break;
    case 19:
        ParsedAssembler->Production(18, 6);
        break;
    case 20:
        ParsedAssembler->Production(19, 6);
        break;
    case 21:
        ParsedAssembler->Production(20, 3);
        break;
    case 22:
        ParsedAssembler->Production(21, 2);
        break;
    case 23:
        ParsedAssembler->Production(22, 3);
        break;
    case 24:
        ParsedAssembler->Production(23, 1);
        break;
    case 25:
        ParsedAssembler->Production(24, 2);
        break;
    case 26:
        ParsedAssembler->Production(25, 1);
        break;
    case 27:
        ParsedAssembler->Production(26, 1);
        break;
    case 28:
        ParsedAssembler->Production(27, 1);
        break;
    case 29:
        ParsedAssembler->Production(28, 2);
        break;
    case 30:
        ParsedAssembler->Production(29, 1);
        break;
    case 31:
        ParsedAssembler->Production(30, 2);
        break;
    case 32:
        ParsedAssembler->Production(33, 1);
        break;
    case 33:
        ParsedAssembler->Production(34, 2);
        break;
    case 34:
        ParsedAssembler->Production(35, 1);
        break;
    case 35:
        ParsedAssembler->Production(36, 2);
        break;
    case 36:
        ParsedAssembler->Production(37, 1);
        break;
    case 37:
        ParsedAssembler->Production(38, 1);
        break;
    case 38:
        ParsedAssembler->Production(39, 0);
        break;
    case 39:
        ParsedAssembler->Production(40, 0);
        break;
    case 40:
        ParsedAssembler->Production(41, 1);
        break;
    case 41:
        ParsedAssembler->Production(42, 1);
        break;
    case 42:
        ParsedAssembler->Production(43, 1);
        break;
    case 43:
        ParsedAssembler->Production(44, 1);
        break;
    case 44:
        ParsedAssembler->Production(45, 1);
        break;
    case 45:
        ParsedAssembler->Production(46, 1);
        break;
    case 46:
        ParsedAssembler->Production(47, 1);
        break;
    case 47:
        ParsedAssembler->Production(48, 1);
        break;
    case 48:
        ParsedAssembler->Production(49, 1);
        break;
    case 49:
        ParsedAssembler->Production(50, 0);
        break;
    case 50:
        ParsedAssembler->Production(51, 0);
        break;
    case 51:
        ParsedAssembler->Production(52, 0);
        break;
    case 52:
        ParsedAssembler->Production(53, 0);
        break;
    case 53:
        ParsedAssembler->Production(54, 0);
        break;
    case 54:
        ParsedAssembler->Production(55, 0);
        break;
    case 55:
        ParsedAssembler->Production(56, 0);
        break;
    case 56:
        ParsedAssembler->Production(57, 0);
        break;
    case 57:
        ParsedAssembler->Production(58, 0);
        break;
    case 58:
        ParsedAssembler->Production(59, 0);
        break;
    case 59:
        ParsedAssembler->Production(60, 0);
        break;
    case 60:
        ParsedAssembler->Production(61, 0);
        break;
    case 61:
        ParsedAssembler->Production(62, 0);
        break;
    case 62:
        ParsedAssembler->Production(63, 0);
        break;
    }
    AssemblerStateTop -= length;
    state = *AssemblerStateTop;
    AssemblerValueTop -= length;
    length = AssemblerLeftSides[entry];
    if (state == 0 && length == 0) {
        state = ASSEMBLER_FINAL_STATE;
        *++AssemblerStateTop = ASSEMBLER_FINAL_STATE;
        *++AssemblerValueTop = AssemblerRuleValue;
        if (AssemblerLookahead < 0) {
            AssemblerLookahead = ParsedAssembler->NextSymbol();
            if (AssemblerLookahead < 0) {
                AssemblerLookahead = 0;
            }
        }
        if (AssemblerLookahead == 0) {
            goto accept;
        }
        goto next;
    }
    entry = AssemblerGotos[length];
    if (entry != 0 && (entry += state) >= 0 && entry <= ASSEMBLER_LAST_ENTRY
        && AssemblerCheck[entry] == state) {
        state = AssemblerTable[entry];
    } else {
        state = AssemblerDefaultGotos[length];
    }
    if (AssemblerStateTop >= AssemblerStates + ASSEMBLER_STACK_SIZE - 1) {
        goto overflow;
    }
    *++AssemblerStateTop = state;
    *++AssemblerValueTop = AssemblerRuleValue;
    goto next;
overflow:
    SyntaxError(ParsedAssembler, "yacc stack overflow");
fail:
    return 1;
accept:
    return 0;
}
