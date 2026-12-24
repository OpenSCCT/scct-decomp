// shader_grammar.cpp -- runs the grammar of the shader language over the symbols of the lexer
//
// The names are invented. The rules themselves are in CShaderParser::Production.
#include <stddef.h>
#include "buffer.h"
#include "shader_grammar.h"

// Parses a whole shader. Returns 0 when the grammar accepts it and 1 when it gives up.
int ParseGrammar()
{
    int length;
    int entry;
    int state;
    GrammarErrorCount = 0;
    GrammarErrorDepth = 0;
    GrammarLookahead = -1;
    GrammarStateTop = GrammarStates;
    GrammarValueTop = GrammarValues;
    *GrammarStateTop = state = 0;
next:
    entry = GrammarDefaultRules[state];
    if (entry != 0) {
        goto reduce;
    }
    if (GrammarLookahead < 0) {
        GrammarLookahead = GrammarParser->NextSymbol();
        if (GrammarLookahead < 0) {
            GrammarLookahead = 0;
        }
    }
    entry = GrammarShifts[state];
    if (entry != 0 && (entry += GrammarLookahead) >= 0 && entry <= GRAMMAR_LAST_ENTRY
        && GrammarCheck[entry] == GrammarLookahead) {
        if (GrammarStateTop >= GrammarStates + GRAMMAR_STACK_SIZE - 1) {
            goto overflow;
        }
        *++GrammarStateTop = state = GrammarTable[entry];
        *++GrammarValueTop = GrammarSymbolValue;
        GrammarLookahead = -1;
        if (GrammarErrorDepth > 0) {
            GrammarErrorDepth--;
        }
        goto next;
    }
    entry = GrammarReductions[state];
    if (entry != 0 && (entry += GrammarLookahead) >= 0 && entry <= GRAMMAR_LAST_ENTRY
        && GrammarCheck[entry] == GrammarLookahead) {
        entry = GrammarTable[entry];
        goto reduce;
    }
    if (GrammarErrorDepth == 0) {
        SyntaxError(GrammarParser, "syntax error");
        GrammarErrorCount++;
    }
    if (GrammarErrorDepth < 3) {
        GrammarErrorDepth = 3;
        for (;;) {
            entry = GrammarShifts[*GrammarStateTop];
            if (entry != 0 && (entry += GRAMMAR_ERROR_SYMBOL) >= 0
                && entry <= GRAMMAR_LAST_ENTRY && GrammarCheck[entry] == GRAMMAR_ERROR_SYMBOL) {
                if (GrammarStateTop >= GrammarStates + GRAMMAR_STACK_SIZE - 1) {
                    goto overflow;
                }
                *++GrammarStateTop = state = GrammarTable[entry];
                *++GrammarValueTop = GrammarSymbolValue;
                goto next;
            }
            if (GrammarStateTop <= GrammarStates) {
                goto fail;
            }
            GrammarStateTop--;
            GrammarValueTop--;
        }
    }
    if (GrammarLookahead == 0) {
        goto fail;
    }
    GrammarLookahead = -1;
    goto next;
reduce:
    length = GrammarLengths[entry];
    GrammarRuleValue = GrammarValueTop[1 - length];
    switch (entry) {
    case 1:
        GrammarParser->Production(0, 0);
        break;
    case 2:
        GrammarParser->Production(1, 1);
        break;
    case 3:
        GrammarParser->Production(2, 1);
        break;
    case 4:
        GrammarParser->Production(3, 2);
        break;
    case 5:
        GrammarParser->Production(4, 1);
        break;
    case 6:
        GrammarParser->Production(5, 1);
        break;
    case 7:
        GrammarParser->Production(6, 1);
        break;
    case 8:
        GrammarParser->Production(7, 1);
        break;
    case 9:
        GrammarParser->Production(8, 1);
        break;
    case 10:
        GrammarParser->Production(9, 1);
        break;
    case 11:
        GrammarParser->Production(10, 2);
        break;
    case 12:
        GrammarParser->Production(11, 0);
        break;
    case 13:
        GrammarParser->Production(12, 0);
        break;
    case 14:
        GrammarParser->Production(13, 0);
        break;
    case 15:
        GrammarParser->Production(14, 0);
        break;
    case 16:
        GrammarParser->Production(15, 0);
        break;
    case 17:
        GrammarParser->Production(16, 0);
        break;
    case 18:
        GrammarParser->Production(17, 1);
        break;
    case 19:
        GrammarParser->Production(18, 1);
        break;
    case 20:
        GrammarParser->Production(19, 1);
        break;
    case 21:
        GrammarParser->Production(20, 2);
        break;
    case 22:
        GrammarParser->Production(21, 0);
        break;
    case 23:
        GrammarParser->Production(22, 0);
        break;
    case 24:
        GrammarParser->Production(23, 0);
        break;
    case 25:
        GrammarParser->Production(24, 1);
        break;
    case 26:
        GrammarParser->Production(25, 2);
        break;
    case 27:
        GrammarParser->Production(28, 1);
        break;
    case 28:
        GrammarParser->Production(29, 2);
        break;
    case 29:
        GrammarParser->Production(30, 2);
        break;
    case 30:
        GrammarParser->Production(31, 2);
        break;
    case 31:
        GrammarParser->Production(32, 1);
        break;
    case 32:
        GrammarParser->Production(33, 1);
        break;
    case 33:
        GrammarParser->Production(34, 2);
        break;
    case 34:
        GrammarParser->Production(35, 1);
        break;
    case 35:
        GrammarParser->Production(36, 1);
        break;
    case 36:
        GrammarParser->Production(37, 1);
        break;
    case 37:
        GrammarParser->Production(38, 1);
        break;
    case 38:
        GrammarParser->Production(39, 1);
        break;
    case 39:
        GrammarParser->Production(40, 2);
        break;
    case 40:
        GrammarParser->Production(41, 1);
        break;
    case 41:
        GrammarParser->Production(42, 2);
        break;
    case 42:
        GrammarParser->Production(43, 0);
        break;
    case 43:
        GrammarParser->Production(44, 1);
        break;
    case 44:
        GrammarParser->Production(45, 1);
        break;
    case 45:
        GrammarParser->Production(46, 1);
        break;
    case 46:
        GrammarParser->Production(47, 1);
        break;
    case 47:
        GrammarParser->Production(48, 0);
        break;
    case 48:
        GrammarParser->Production(49, 0);
        break;
    case 49:
        GrammarParser->Production(50, 0);
        break;
    case 50:
        GrammarParser->Production(51, 0);
        break;
    case 51:
        GrammarParser->Production(52, 0);
        break;
    case 52:
        GrammarParser->Production(53, 0);
        break;
    case 53:
        GrammarParser->Production(54, 2);
        break;
    case 54:
        GrammarParser->Production(55, 0);
        break;
    case 55:
        GrammarParser->Production(56, 3);
        break;
    case 56:
        GrammarParser->Production(57, 0);
        break;
    case 57:
        GrammarParser->Production(58, 0);
        break;
    case 58:
        GrammarParser->Production(59, 0);
        break;
    case 59:
        GrammarParser->Production(60, 0);
        break;
    case 60:
        GrammarParser->Production(61, 0);
        break;
    case 61:
        GrammarParser->Production(62, 0);
        break;
    case 62:
        GrammarParser->Production(63, 0);
        break;
    case 63:
        GrammarParser->Production(64, 0);
        break;
    case 64:
        GrammarParser->Production(65, 0);
        break;
    case 65:
        GrammarParser->Production(66, 0);
        break;
    case 66:
        GrammarParser->Production(67, 0);
        break;
    case 67:
        GrammarParser->Production(68, 0);
        break;
    case 68:
        GrammarParser->Production(69, 0);
        break;
    case 69:
        GrammarParser->Production(70, 0);
        break;
    case 70:
        GrammarParser->Production(71, 0);
        break;
    case 71:
        GrammarParser->Production(72, 2);
        break;
    case 72:
        GrammarParser->Production(73, 3);
        break;
    case 73:
        GrammarParser->Production(74, 3);
        break;
    case 74:
        GrammarParser->Production(75, 4);
        break;
    case 75:
        GrammarParser->Production(76, 1);
        break;
    case 76:
        GrammarParser->Production(77, 2);
        break;
    case 77:
        GrammarParser->Production(78, 0);
        break;
    case 78:
        GrammarParser->Production(79, 1);
        break;
    case 79:
        GrammarParser->Production(80, 2);
        break;
    case 80:
        GrammarParser->Production(81, 0);
        break;
    case 81:
        GrammarParser->Production(82, 1);
        break;
    case 82:
        GrammarParser->Production(83, 1);
        break;
    case 83:
        GrammarParser->Production(84, 1);
        break;
    case 84:
        GrammarParser->Production(85, 2);
        break;
    case 85:
        GrammarParser->Production(86, 0);
        break;
    case 86:
        GrammarParser->Production(87, 1);
        break;
    case 87:
        GrammarParser->Production(88, 1);
        break;
    case 88:
        GrammarParser->Production(89, 2);
        break;
    case 89:
        GrammarParser->Production(90, 2);
        break;
    case 90:
        GrammarParser->Production(91, 3);
        break;
    case 91:
        GrammarParser->Production(92, 0);
        break;
    case 92:
        GrammarParser->Production(93, 1);
        break;
    case 93:
        GrammarParser->Production(94, 0);
        break;
    case 94:
        GrammarParser->Production(95, 1);
        break;
    case 95:
        GrammarParser->Production(96, 2);
        break;
    case 96:
        GrammarParser->Production(97, 0);
        break;
    case 97:
        GrammarParser->Production(98, 1);
        break;
    case 98:
        GrammarParser->Production(99, 1);
        break;
    case 99:
        GrammarParser->Production(100, 1);
        break;
    case 100:
        GrammarParser->Production(101, 0);
        break;
    case 101:
        GrammarParser->Production(102, 1);
        break;
    case 102:
        GrammarParser->Production(103, 2);
        break;
    case 103:
        GrammarParser->Production(104, 2);
        break;
    case 104:
        GrammarParser->Production(105, 1);
        break;
    case 105:
        GrammarParser->Production(106, 2);
        break;
    case 106:
        GrammarParser->Production(107, 4);
        break;
    case 107:
        GrammarParser->Production(108, 1);
        break;
    case 108:
        GrammarParser->Production(109, 1);
        break;
    case 109:
        GrammarParser->Production(110, 2);
        break;
    case 110:
        GrammarParser->Production(111, 1);
        break;
    case 111:
        GrammarParser->Production(112, 3);
        break;
    case 112:
        GrammarParser->Production(113, 4);
        break;
    case 113:
        GrammarParser->Production(114, 2);
        break;
    case 114:
        GrammarParser->Production(115, 2);
        break;
    case 115:
        GrammarParser->Production(116, 3);
        break;
    case 116:
        GrammarParser->Production(117, 0);
        break;
    case 117:
        GrammarParser->Production(118, 0);
        break;
    case 118:
        GrammarParser->Production(119, 1);
        break;
    case 119:
        GrammarParser->Production(120, 2);
        break;
    case 120:
        GrammarParser->Production(121, 2);
        break;
    case 121:
        GrammarParser->Production(122, 1);
        break;
    case 122:
        GrammarParser->Production(123, 2);
        break;
    case 123:
        GrammarParser->Production(126, 1);
        break;
    case 124:
        GrammarParser->Production(127, 2);
        break;
    case 125:
        GrammarParser->Production(128, 0);
        break;
    case 126:
        GrammarParser->Production(129, 0);
        break;
    case 127:
        GrammarParser->Production(130, 0);
        break;
    case 128:
        GrammarParser->Production(131, 0);
        break;
    case 129:
        GrammarParser->Production(132, 1);
        break;
    case 130:
        GrammarParser->Production(133, 3);
        break;
    case 131:
        GrammarParser->Production(134, 2);
        break;
    case 132:
        GrammarParser->Production(135, 3);
        break;
    case 133:
        GrammarParser->Production(136, 0);
        break;
    case 134:
        GrammarParser->Production(137, 0);
        break;
    case 135:
        GrammarParser->Production(138, 1);
        break;
    case 136:
        GrammarParser->Production(139, 2);
        break;
    case 137:
        GrammarParser->Production(140, 3);
        break;
    case 138:
        GrammarParser->Production(141, 2);
        break;
    case 139:
        GrammarParser->Production(142, 3);
        break;
    case 140:
        GrammarParser->Production(143, 0);
        break;
    case 141:
        GrammarParser->Production(144, 0);
        break;
    case 142:
        GrammarParser->Production(145, 1);
        break;
    case 143:
        GrammarParser->Production(146, 2);
        break;
    case 144:
        GrammarParser->Production(147, 5);
        break;
    case 145:
        GrammarParser->Production(148, 0);
        break;
    case 146:
        GrammarParser->Production(149, 1);
        break;
    case 147:
        GrammarParser->Production(150, 0);
        break;
    case 148:
        GrammarParser->Production(151, 0);
        break;
    case 149:
        GrammarParser->Production(152, 2);
        break;
    case 150:
        GrammarParser->Production(153, 3);
        break;
    case 151:
        GrammarParser->Production(154, 0);
        break;
    case 152:
        GrammarParser->Production(155, 0);
        break;
    case 153:
        GrammarParser->Production(156, 1);
        break;
    case 154:
        GrammarParser->Production(157, 2);
        break;
    case 155:
        GrammarParser->Production(158, 1);
        break;
    case 156:
        GrammarParser->Production(159, 1);
        break;
    case 157:
        GrammarParser->Production(160, 1);
        break;
    case 158:
        GrammarParser->Production(161, 1);
        break;
    case 159:
        GrammarParser->Production(162, 0);
        break;
    case 160:
        GrammarParser->Production(163, 1);
        break;
    case 161:
        GrammarParser->Production(164, 0);
        break;
    case 162:
        GrammarParser->Production(165, 1);
        break;
    case 163:
        GrammarParser->Production(166, 2);
        break;
    case 164:
        GrammarParser->Production(167, 1);
        break;
    case 165:
        GrammarParser->Production(168, 1);
        break;
    case 166:
        GrammarParser->Production(169, 2);
        break;
    case 167:
        GrammarParser->Production(170, 5);
        break;
    case 168:
        GrammarParser->Production(171, 1);
        break;
    case 169:
        GrammarParser->Production(172, 2);
        break;
    case 170:
        GrammarParser->Production(173, 5);
        break;
    case 171:
        GrammarParser->Production(174, 2);
        break;
    case 172:
        GrammarParser->Production(175, 3);
        break;
    case 173:
        GrammarParser->Production(176, 0);
        break;
    case 174:
        GrammarParser->Production(177, 0);
        break;
    case 175:
        GrammarParser->Production(178, 1);
        break;
    case 176:
        GrammarParser->Production(179, 1);
        break;
    case 177:
        GrammarParser->Production(180, 0);
        break;
    case 178:
        GrammarParser->Production(181, 1);
        break;
    case 179:
        GrammarParser->Production(182, 0);
        break;
    case 180:
        GrammarParser->Production(183, 1);
        break;
    case 181:
        GrammarParser->Production(184, 1);
        break;
    case 182:
        GrammarParser->Production(185, 2);
        break;
    case 183:
        GrammarParser->Production(186, 1);
        break;
    case 184:
        GrammarParser->Production(187, 1);
        break;
    case 185:
        GrammarParser->Production(188, 1);
        break;
    case 186:
        GrammarParser->Production(189, 1);
        break;
    case 187:
        GrammarParser->Production(190, 1);
        break;
    case 188:
        GrammarParser->Production(191, 0);
        break;
    case 189:
        GrammarParser->Production(192, 0);
        break;
    case 190:
        GrammarParser->Production(193, 1);
        break;
    case 191:
        GrammarParser->Production(194, 1);
        break;
    case 192:
        GrammarParser->Production(195, 1);
        break;
    case 193:
        GrammarParser->Production(196, 1);
        break;
    case 194:
        GrammarParser->Production(197, 1);
        break;
    case 195:
        GrammarParser->Production(198, 2);
        break;
    case 196:
        GrammarParser->Production(199, 2);
        break;
    case 197:
        GrammarParser->Production(200, 2);
        break;
    case 198:
        GrammarParser->Production(201, 1);
        break;
    case 199:
        GrammarParser->Production(202, 1);
        break;
    case 200:
        GrammarParser->Production(203, 2);
        break;
    case 201:
        GrammarParser->Production(204, 1);
        break;
    case 202:
        GrammarParser->Production(205, 1);
        break;
    case 203:
        GrammarParser->Production(206, 3);
        break;
    case 204:
        GrammarParser->Production(207, 1);
        break;
    case 205:
        GrammarParser->Production(208, 3);
        break;
    case 206:
        GrammarParser->Production(209, 1);
        break;
    case 207:
        GrammarParser->Production(210, 1);
        break;
    case 208:
        GrammarParser->Production(211, 1);
        break;
    case 209:
        GrammarParser->Production(212, 2);
        break;
    case 210:
        GrammarParser->Production(213, 2);
        break;
    case 211:
        GrammarParser->Production(214, 1);
        break;
    case 212:
        GrammarParser->Production(215, 1);
        break;
    case 213:
        GrammarParser->Production(216, 1);
        break;
    case 214:
        GrammarParser->Production(217, 1);
        break;
    case 215:
        GrammarParser->Production(218, 1);
        break;
    case 216:
        GrammarParser->Production(219, 1);
        break;
    case 217:
        GrammarParser->Production(220, 1);
        break;
    case 218:
        GrammarParser->Production(221, 1);
        break;
    case 219:
        GrammarParser->Production(222, 1);
        break;
    case 220:
        GrammarParser->Production(223, 2);
        break;
    case 221:
        GrammarParser->Production(224, 1);
        break;
    case 222:
        GrammarParser->Production(225, 2);
        break;
    case 223:
        GrammarParser->Production(226, 2);
        break;
    case 224:
        GrammarParser->Production(227, 2);
        break;
    case 225:
        GrammarParser->Production(228, 1);
        break;
    case 226:
        GrammarParser->Production(229, 2);
        break;
    case 227:
        GrammarParser->Production(230, 2);
        break;
    case 228:
        GrammarParser->Production(231, 1);
        break;
    case 229:
        GrammarParser->Production(232, 2);
        break;
    case 230:
        GrammarParser->Production(233, 2);
        break;
    case 231:
        GrammarParser->Production(234, 2);
        break;
    case 232:
        GrammarParser->Production(235, 2);
        break;
    case 233:
        GrammarParser->Production(236, 1);
        break;
    case 234:
        GrammarParser->Production(237, 2);
        break;
    case 235:
        GrammarParser->Production(238, 2);
        break;
    case 236:
        GrammarParser->Production(239, 1);
        break;
    case 237:
        GrammarParser->Production(240, 2);
        break;
    case 238:
        GrammarParser->Production(241, 1);
        break;
    case 239:
        GrammarParser->Production(242, 2);
        break;
    case 240:
        GrammarParser->Production(250, 1);
        break;
    case 241:
        GrammarParser->Production(251, 3);
        break;
    case 242:
        GrammarParser->Production(243, 1);
        break;
    case 243:
        GrammarParser->Production(244, 2);
        break;
    case 244:
        GrammarParser->Production(245, 2);
        break;
    case 245:
        GrammarParser->Production(246, 2);
        break;
    case 246:
        GrammarParser->Production(247, 2);
        break;
    case 247:
        GrammarParser->Production(248, 2);
        break;
    case 248:
        GrammarParser->Production(249, 2);
        break;
    case 249:
        GrammarParser->Production(252, 1);
        break;
    case 250:
        GrammarParser->Production(253, 2);
        break;
    case 251:
        GrammarParser->Production(254, 0);
        break;
    case 252:
        GrammarParser->Production(255, 1);
        break;
    case 253:
        GrammarParser->Production(256, 1);
        break;
    case 254:
        GrammarParser->Production(257, 1);
        break;
    case 255:
        GrammarParser->Production(258, 1);
        break;
    case 256:
        GrammarParser->Production(259, 1);
        break;
    case 257:
        GrammarParser->Production(260, 2);
        break;
    case 258:
        GrammarParser->Production(261, 1);
        break;
    case 259:
        GrammarParser->Production(262, 1);
        break;
    case 260:
        GrammarParser->Production(263, 2);
        break;
    case 261:
        GrammarParser->Production(264, 1);
        break;
    case 262:
        GrammarParser->Production(265, 1);
        break;
    case 263:
        GrammarParser->Production(266, 1);
        break;
    case 264:
        GrammarParser->Production(267, 1);
        break;
    case 265:
        GrammarParser->Production(268, 1);
        break;
    case 266:
        GrammarParser->Production(269, 2);
        break;
    case 267:
        GrammarParser->Production(270, 1);
        break;
    case 268:
        GrammarParser->Production(271, 0);
        break;
    case 269:
        GrammarParser->Production(272, 0);
        break;
    case 270:
        GrammarParser->Production(273, 0);
        break;
    case 271:
        GrammarParser->Production(274, 1);
        break;
    case 272:
        GrammarParser->Production(275, 1);
        break;
    case 273:
        GrammarParser->Production(276, 0);
        break;
    case 274:
        GrammarParser->Production(277, 1);
        break;
    case 275:
        GrammarParser->Production(278, 1);
        break;
    case 276:
        GrammarParser->Production(279, 0);
        break;
    case 277:
        GrammarParser->Production(280, 0);
        break;
    case 278:
        GrammarParser->Production(281, 0);
        break;
    case 279:
        GrammarParser->Production(282, 0);
        break;
    case 280:
        GrammarParser->Production(283, 0);
        break;
    case 281:
        GrammarParser->Production(284, 0);
        break;
    case 282:
        GrammarParser->Production(285, 0);
        break;
    case 283:
        GrammarParser->Production(286, 0);
        break;
    case 284:
        GrammarParser->Production(287, 0);
        break;
    case 285:
        GrammarParser->Production(288, 0);
        break;
    case 286:
        GrammarParser->Production(289, 0);
        break;
    case 287:
        GrammarParser->Production(290, 0);
        break;
    case 288:
        GrammarParser->Production(291, 0);
        break;
    }
    GrammarStateTop -= length;
    state = *GrammarStateTop;
    GrammarValueTop -= length;
    length = GrammarLeftSides[entry];
    if (state == 0 && length == 0) {
        state = GRAMMAR_FINAL_STATE;
        *++GrammarStateTop = GRAMMAR_FINAL_STATE;
        *++GrammarValueTop = GrammarRuleValue;
        if (GrammarLookahead < 0) {
            GrammarLookahead = GrammarParser->NextSymbol();
            if (GrammarLookahead < 0) {
                GrammarLookahead = 0;
            }
        }
        if (GrammarLookahead == 0) {
            goto accept;
        }
        goto next;
    }
    entry = GrammarGotos[length];
    if (entry != 0 && (entry += state) >= 0 && entry <= GRAMMAR_LAST_ENTRY
        && GrammarCheck[entry] == state) {
        state = GrammarTable[entry];
    } else {
        state = GrammarDefaultGotos[length];
    }
    if (GrammarStateTop >= GrammarStates + GRAMMAR_STACK_SIZE - 1) {
        goto overflow;
    }
    *++GrammarStateTop = state;
    *++GrammarValueTop = GrammarRuleValue;
    goto next;
overflow:
    SyntaxError(GrammarParser, "yacc stack overflow");
fail:
    return 1;
accept:
    return 0;
}

// Parses the source of a tokenizer and hands the program over to the caller.
int CShaderParser::Parse(CShaderTokenizer *tokenizer, unsigned int flags, CNode **program)
{
    if (!program) {
        return D3DERR_INVALIDCALL;
    }
    *program = NULL;
    delete Stack;
    delete Scope;
    Flags = flags;
    Tokenizer = tokenizer;
    Stack = NULL;
    Scope = NULL;
    Usages = NULL;
    Function = NULL;
    LastContext = 0;
    bError = 0;
    bFatal = 0;
    bStates = 1;
    NextId = 0;
    Techniques = 0;
    FunctionCount = 0;
    NextComponent = 0;
    GrammarParser = this;
    int hr = Tokenizer->SetEndOfLine(1);
    if (FAILED(hr)) {
        return hr;
    }
    PushScope(SCOPE_GLOBAL, 0);
    if (ParseGrammar()) {
        bError = 1;
    }
    hr = Tokenizer->SkipLine();
    if (FAILED(hr)) {
        return hr;
    }
    if (!bError) {
        *program = Stack->Value;
        Stack->Value = NULL;
    }
    return bError ? E_FAIL : S_OK;
}
