/* versus_d3dx_shader_opcodes.cpp -- mnemonic table of the D3DX8 shader assembler */

#include "versus_d3dx_shader_assembler.h"
#include <string.h>

/* FAKEMATCH: the original tests for "cnd" and "expp" are part of some grouping that is not known.
   A helper of their own gives those two the extra jump that decides which copy of the shared
   tails the compiler keeps. */
static __forceinline BOOL IsConditional(const char *name, DWORD &opcode, int &token)
{
    if (!strcmp(name, "cnd")) {
        opcode = 80;
        token = TOKEN_OPCODE_4;
        return 1;
    }
    return 0;
}

static __forceinline BOOL IsPartialExponent(const char *name, DWORD &opcode, int &token)
{
    if (!strcmp(name, "expp")) {
        opcode = 78;
        token = TOKEN_OPCODE_2;
        return 1;
    }
    return 0;
}

/* CShaderAssembler::LookUpOpcode: finds the Direct3D opcode and the parser token of a mnemonic.
   The mnemonics depend on the kind and the version of the shader. */
__forceinline BOOL CShaderAssembler::LookUpOpcode(const char *name, DWORD &opcode, int &token)
{
    if (!strcmp(name, "nop")) {
        opcode = 0;
        token = TOKEN_OPCODE_0;
        return 1;
    }
    if (!strcmp(name, "mov")) {
        opcode = 1;
        token = TOKEN_OPCODE_2;
        return 1;
    }
    if (!strcmp(name, "add")) {
        opcode = 2;
        token = TOKEN_OPCODE_3;
        return 1;
    }
    if (!strcmp(name, "sub")) {
        opcode = 3;
        token = TOKEN_OPCODE_3;
        return 1;
    }
    if (!strcmp(name, "mad")) {
        opcode = 4;
        token = TOKEN_OPCODE_4;
        return 1;
    }
    if (!strcmp(name, "mul")) {
        opcode = 5;
        token = TOKEN_OPCODE_3;
        return 1;
    }
    if (!strcmp(name, "dp3")) {
        opcode = 8;
        token = TOKEN_OPCODE_3;
        return 1;
    }
    if (!strcmp(name, "dp4")) {
        opcode = 9;
        token = TOKEN_OPCODE_3;
        return 1;
    }
    if (!strcmp(name, "frc")) {
        opcode = 19;
        token = TOKEN_OPCODE_2;
        return 1;
    }
    if (bPixelShader) {
        if (!strcmp(name, "lrp")) {
            opcode = 18;
            token = TOKEN_OPCODE_4;
            return 1;
        }
        if (IsConditional(name, opcode, token))
            return 1;
        if (!strcmp(name, "cmp")) {
            opcode = 88;
            token = TOKEN_OPCODE_4;
            return 1;
        }
        if (Version < 0xffff0104) {
            if (!strcmp(name, "texcoord")) {
                opcode = 64;
                token = TOKEN_OPCODE_1;
                return 1;
            }
            if (!strcmp(name, "texkill")) {
                opcode = 65;
                token = TOKEN_OPCODE_1;
                return 1;
            }
            if (!strcmp(name, "tex")) {
                opcode = 66;
                token = TOKEN_OPCODE_1;
                return 1;
            }
            if (!strcmp(name, "texbem")) {
                opcode = 67;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texbeml")) {
                opcode = 68;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texreg2ar")) {
                opcode = 69;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texreg2gb")) {
                opcode = 70;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x2pad")) {
                opcode = 71;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x2tex")) {
                opcode = 72;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x3pad")) {
                opcode = 73;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x3tex")) {
                opcode = 74;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x3spec")) {
                opcode = 76;
                token = TOKEN_OPCODE_3;
                return 1;
            }
            if (!strcmp(name, "texm3x3vspec")) {
                opcode = 77;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x2depth")) {
                opcode = 84;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texdp3")) {
                opcode = 85;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texreg2rgb")) {
                opcode = 82;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texm3x3")) {
                opcode = 86;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texdp3tex")) {
                opcode = 83;
                token = TOKEN_OPCODE_2;
                return 1;
            }
        } else {
            if (!strcmp(name, "phase")) {
                opcode = 0xfffd;
                token = TOKEN_OPCODE_0;
                return 1;
            }
            if (!strcmp(name, "texcrd")) {
                opcode = 64;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "texkill")) {
                opcode = 65;
                token = TOKEN_OPCODE_1;
                return 1;
            }
            if (!strcmp(name, "texdepth")) {
                opcode = 87;
                token = TOKEN_OPCODE_1;
                return 1;
            }
            if (!strcmp(name, "texld")) {
                opcode = 66;
                token = TOKEN_OPCODE_2;
                return 1;
            }
            if (!strcmp(name, "bem")) {
                opcode = 89;
                token = TOKEN_OPCODE_3;
                return 1;
            }
        }
    }
    if (!bPixelShader) {
        if (!strcmp(name, "rcp")) {
            opcode = 6;
            token = TOKEN_OPCODE_2;
            return 1;
        }
        if (!strcmp(name, "rsq")) {
            opcode = 7;
            token = TOKEN_OPCODE_2;
            return 1;
        }
        if (!strcmp(name, "min")) {
            opcode = 10;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "max")) {
            opcode = 11;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "slt")) {
            opcode = 12;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "sge")) {
            opcode = 13;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "exp")) {
            opcode = 14;
            token = TOKEN_OPCODE_2;
            return 1;
        }
        if (!strcmp(name, "log")) {
            opcode = 15;
            token = TOKEN_OPCODE_2;
            return 1;
        }
        if (!strcmp(name, "lit")) {
            opcode = 16;
            token = TOKEN_OPCODE_2;
            return 1;
        }
        if (!strcmp(name, "dst")) {
            opcode = 17;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "m4x4")) {
            opcode = 20;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "m4x3")) {
            opcode = 21;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "m3x4")) {
            opcode = 22;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "m3x3")) {
            opcode = 23;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (!strcmp(name, "m3x2")) {
            opcode = 24;
            token = TOKEN_OPCODE_3;
            return 1;
        }
        if (IsPartialExponent(name, opcode, token))
            return 1;
        if (!strcmp(name, "logp")) {
            opcode = 79;
            token = TOKEN_OPCODE_2;
            return 1;
        }
    }
    return 0;
}

/* CShaderAssembler::DecodeOpcode: splits the token into mnemonic, shift suffix and "_sat", and
   returns the parser token for it. */
int CShaderAssembler::DecodeOpcode()
{
    char name[16];
    DWORD modifiers = 0;
    const char *shift = 0;
    const char *shiftEnd = 0;
    const char *saturate = 0;
    const char *saturateEnd = 0;
    DWORD opcode;
    int token;

    const char *p = Token;
    const char *start = p;
    while (*p && *p != '_')
        p++;
    const char *end = p;
    if (*p) {
        p++;
        shift = p;
        while (*p && *p != '_')
            p++;
        shiftEnd = p;
        if (*p) {
            p++;
            saturate = p;
            while (*p)
                p++;
            saturateEnd = p;
        }
    }

    UINT length = end - start;
    if (length > 15)
        return TOKEN_IDENTIFIER;
    memcpy(name, start, length);
    name[length] = 0;

    if (!LookUpOpcode(name, opcode, token))
        return TOKEN_IDENTIFIER;
    if (shift) {
        if (!bPixelShader)
            return TOKEN_IDENTIFIER;
        UINT shiftLength = shiftEnd - shift;
        if (shiftLength > 15)
            return TOKEN_IDENTIFIER;
        memcpy(name, shift, shiftLength);
        name[shiftLength] = 0;
        if (!strcmp(name, "x8")) {
            modifiers = 0x03000000;
        } else if (!strcmp(name, "x4")) {
            modifiers = 0x02000000;
        } else if (!strcmp(name, "x2")) {
            modifiers = 0x01000000;
        } else if (!strcmp(name, "d2")) {
            modifiers = 0x0f000000;
        } else if (!strcmp(name, "d4")) {
            modifiers = 0x0e000000;
        } else if (!strcmp(name, "d8")) {
            modifiers = 0x0d000000;
        } else if (!saturate) {
            saturate = shift;
            saturateEnd = shiftEnd;
        } else {
            return TOKEN_IDENTIFIER;
        }
    }

    if (saturate) {
        if (!bPixelShader)
            return TOKEN_IDENTIFIER;
        UINT saturateLength = saturateEnd - saturate;
        if (saturateLength > 15)
            return TOKEN_IDENTIFIER;
        memcpy(name, saturate, saturateLength);
        name[saturateLength] = 0;
        if (strcmp(name, "sat"))
            return TOKEN_IDENTIFIER;
        modifiers |= 0x00100000;
    }

    Opcode = opcode;
    OpcodeModifiers = modifiers;
    return token;
}
