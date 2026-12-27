// shader_tokens.cpp -- D3DX 9: what the tokens of a finished shader tell
//
// The functions have the names of the public Direct3D 9 interface. The other names are invented.
#include <stddef.h>
#include <string.h>

#include "d3dx_error.h"
#include "constant_table.h"
#include "shader_assembler.h"
#include "shader_tokens.h"

// D3DXFindShaderComment: finds the comment of a shader that starts with a tag.
extern "C" HRESULT __stdcall D3DXFindShaderComment(const DWORD *function, DWORD fourCC,
    const void **data, UINT *size)
{
    if (data) {
        *data = NULL;
    }
    if (size) {
        *size = 0;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    DWORD version = *function;
    switch (version & SHADER_KIND_MASK) {
    case SHADER_KIND_EFFECT:
    case SHADER_KIND_TEXTURE:
    case SHADER_KIND_VERTEX_FRAGMENT:
    case SHADER_KIND_PIXEL_FRAGMENT:
    case SHADER_KIND_VERTEX:
    case SHADER_KIND_PIXEL:
        break;
    default:
        return D3DXERR_INVALIDDATA;
    }
    for (const DWORD *token = function + 1; ; token++) {
        if (*token & TOKEN_IS_REGISTER) {
            continue;
        }
        if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
            break;
        }
        if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
            UINT length = TOKEN_COMMENT_LENGTH(*token);
            if (length > 1 && fourCC == token[1]) {
                if (data) {
                    *data = token + 2;
                }
                if (size) {
                    *size = (length - 1) * sizeof(DWORD);
                }
                return S_OK;
            }
            token += length;
            continue;
        }
        if (SHADER_VERSION(version) >= 0x200) {
            token += TOKEN_LENGTH(*token);
        } else if (TOKEN_OPCODE(*token) == TOKEN_DEF) {
            token += 5;
        }
    }
    return S_FALSE;
}

// D3DXGetShaderInputSemantics: lists what the input registers of a shader hold.
HRESULT __stdcall D3DXGetShaderInputSemantics(const DWORD *function, D3DXSEMANTIC *semantics,
    UINT *count)
{
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    UINT found = 0;
    if (count) {
        *count = 0;
    }
    DWORD version = *function;
    const DWORD *token;
    switch (version & SHADER_KIND_MASK) {
    case SHADER_KIND_EFFECT:
        return S_OK;
    case SHADER_KIND_VERTEX: {
        BOOL bOld = SHADER_MAJOR_VERSION(*function) < 2;
        for (token = function + 1; ; token++) {
            if (*token & TOKEN_IS_REGISTER) {
                continue;
            }
            if (TOKEN_OPCODE(*token) == TOKEN_DCL
                && REGISTER_TYPE(token[2]) == REGISTER_TYPE_INPUT) {
                if (semantics) {
                    semantics[found].Usage = token[1] & 0xffff;
                    semantics[found].UsageIndex = (token[1] >> 16) & 0x7fff;
                }
                found++;
            }
            if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                break;
            }
            if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                token += TOKEN_COMMENT_LENGTH(*token);
                continue;
            }
            if (!bOld) {
                token += TOKEN_LENGTH(*token);
            } else if (TOKEN_OPCODE(*token) == TOKEN_DEF) {
                token += 5;
            }
        }
        break;
    }
    case SHADER_KIND_PIXEL:
        if (SHADER_MAJOR_VERSION(*function) == 3) {
            for (token = function + 1; ; token++) {
                if (TOKEN_OPCODE(*token) == TOKEN_DCL
                    && REGISTER_TYPE(token[2]) == REGISTER_TYPE_INPUT) {
                    if (semantics) {
                        semantics[found].Usage = token[1] & 0xffff;
                        semantics[found].UsageIndex = (token[1] >> 16) & 0x7fff;
                    }
                    found++;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                    break;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                    token += TOKEN_COMMENT_LENGTH(*token);
                } else {
                    token += TOKEN_LENGTH(*token);
                }
            }
        } else if (SHADER_MAJOR_VERSION(*function) == 2) {
            for (token = function + 1; ; token++) {
                if (TOKEN_OPCODE(*token) == TOKEN_DCL) {
                    UINT number = REGISTER_NUMBER(token[2]);
                    DWORD kind = REGISTER_KIND(token[2]);
                    if (semantics) {
                        if (kind == REGISTER_KIND_TEXTURE) {
                            semantics[found].Usage = USAGE_TEXCOORD;
                            semantics[found].UsageIndex = number;
                        } else if (kind == REGISTER_KIND_INPUT) {
                            if (number >= 2) {
                                return E_FAIL;
                            }
                            semantics[found].Usage = USAGE_COLOR;
                            semantics[found].UsageIndex = 0;
                        } else if (kind != REGISTER_KIND_SAMPLER) {
                            return E_FAIL;
                        }
                    }
                    if (kind != REGISTER_KIND_SAMPLER) {
                        found++;
                    }
                }
                if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                    break;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                    token += TOKEN_COMMENT_LENGTH(*token);
                } else {
                    token += TOKEN_LENGTH(*token);
                }
            }
        } else if (SHADER_MAJOR_VERSION(*function) == 1) {
            BYTE textures[6];
            memset(textures, 0, sizeof(textures));
            BOOL bFirstColor = 0;
            BOOL bSecondColor = 0;
            BOOL bLater = SHADER_MINOR_VERSION(version) == 4;
            for (token = function + 1; ; token++) {
                if (*token & TOKEN_IS_REGISTER) {
                    if (REGISTER_KIND(*token) == REGISTER_KIND_INPUT) {
                        if (REGISTER_NUMBER(*token) == 0) {
                            bFirstColor = 1;
                        } else if (REGISTER_NUMBER(*token) == 1) {
                            bSecondColor = 1;
                        }
                    }
                    if (bLater && REGISTER_KIND(*token) == REGISTER_KIND_TEXTURE) {
                        textures[REGISTER_NUMBER(*token)] = 1;
                    }
                    continue;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                    break;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                    token += TOKEN_COMMENT_LENGTH(*token);
                    continue;
                }
                if (!bLater) {
                    switch (TOKEN_OPCODE(*token)) {
                    case TOKEN_TEXCOORD:
                    case TOKEN_TEXKILL:
                    case TOKEN_TEX:
                    case TOKEN_TEXBEM:
                    case TOKEN_TEXBEML:
                    case TOKEN_TEXREG2AR:
                    case TOKEN_TEXREG2GB:
                    case TOKEN_TEXM3X2PAD:
                    case TOKEN_TEXM3X2TEX:
                    case TOKEN_TEXM3X3PAD:
                    case TOKEN_TEXM3X3TEX:
                    case TOKEN_TEXM3X3SPEC:
                    case TOKEN_TEXM3X3VSPEC:
                    case TOKEN_TEXREG2RGB:
                    case TOKEN_TEXDP3TEX:
                    case TOKEN_TEXM3X2DEPTH:
                    case TOKEN_TEXDP3:
                    case TOKEN_TEXM3X3:
                    case TOKEN_TEXDEPTH:
                        if (REGISTER_KIND(token[1]) == REGISTER_KIND_TEXTURE) {
                            textures[REGISTER_NUMBER(token[1])] = 1;
                        }
                        break;
                    }
                }
                if (SHADER_VERSION(version) >= 0x200) {
                    token += TOKEN_LENGTH(*token);
                } else if (TOKEN_OPCODE(*token) == TOKEN_DEF) {
                    token += 5;
                }
            }
            for (UINT i = 0; i < 6; i++) {
                if (textures[i]) {
                    if (semantics) {
                        semantics[found].Usage = USAGE_TEXCOORD;
                        semantics[found].UsageIndex = i;
                    }
                    found++;
                }
            }
            if (bFirstColor) {
                if (semantics) {
                    semantics[found].Usage = USAGE_COLOR;
                    semantics[found].UsageIndex = 0;
                }
                found++;
            }
            if (bSecondColor) {
                if (semantics) {
                    semantics[found].Usage = USAGE_COLOR;
                    semantics[found].UsageIndex = 1;
                }
                found++;
            }
        } else {
            return E_FAIL;
        }
        break;
    default:
        return D3DXERR_INVALIDDATA;
    }
    if (count) {
        *count = found;
    }
    return S_OK;
}

// D3DXGetShaderOutputSemantics: lists what the output registers of a shader hold.
HRESULT __stdcall D3DXGetShaderOutputSemantics(const DWORD *function, D3DXSEMANTIC *semantics,
    UINT *count)
{
    UINT found = 0;
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    if (count) {
        *count = 0;
    }
    BOOL bOld = SHADER_MAJOR_VERSION(*function) < 2;
    const DWORD *token;
    UINT i;
    switch (*function & SHADER_KIND_MASK) {
    case SHADER_KIND_EFFECT:
        return S_OK;
    case SHADER_KIND_PIXEL:
        if (SHADER_MAJOR_VERSION(*function) < 2) {
            if (semantics) {
                semantics[0].UsageIndex = 0;
                semantics[0].Usage = USAGE_COLOR;
            }
            found = 1;
        } else {
            BYTE colors[16];
            BYTE depths[16];
            memset(colors, 0, sizeof(colors));
            memset(depths, 0, sizeof(depths));
            for (token = function + 1; ; token++) {
                if (*token & TOKEN_IS_REGISTER) {
                    DWORD kind = REGISTER_KIND(*token);
                    UINT number = REGISTER_NUMBER(*token);
                    if (kind == REGISTER_KIND_PIXEL_COLOR) {
                        colors[number] = 1;
                    } else if (kind == REGISTER_KIND_PIXEL_DEPTH) {
                        depths[number] = 1;
                    }
                    continue;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                    break;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                    token += TOKEN_COMMENT_LENGTH(*token);
                } else if (TOKEN_OPCODE(*token) == TOKEN_DEF
                    || TOKEN_OPCODE(*token) == TOKEN_DEFI
                    || TOKEN_OPCODE(*token) == TOKEN_DEFB) {
                    if (bOld) {
                        token += 5;
                    } else {
                        token += TOKEN_LENGTH(*token);
                    }
                } else if (TOKEN_OPCODE(*token) == TOKEN_DCL) {
                    token++;
                }
            }
            for (i = 0; i < 16; i++) {
                if (colors[i]) {
                    if (semantics) {
                        semantics[found].Usage = USAGE_COLOR;
                        semantics[found].UsageIndex = i;
                    }
                    found++;
                }
            }
            for (i = 0; i < 16; i++) {
                if (depths[i]) {
                    if (semantics) {
                        semantics[found].Usage = USAGE_DEPTH;
                        semantics[found].UsageIndex = i;
                    }
                    found++;
                }
            }
        }
        break;
    case SHADER_KIND_VERTEX:
        if (SHADER_MAJOR_VERSION(*function) == 3) {
            for (token = function + 1; ; token++) {
                if (TOKEN_OPCODE(*token) == TOKEN_DCL
                    && REGISTER_TYPE(token[2]) == REGISTER_TYPE_OUTPUT) {
                    if (semantics) {
                        semantics[found].Usage = token[1] & 0xffff;
                        semantics[found].UsageIndex = (token[1] >> 16) & 0x7fff;
                    }
                    found++;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                    break;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                    token += TOKEN_COMMENT_LENGTH(*token);
                } else {
                    token += TOKEN_LENGTH(*token);
                }
            }
        } else {
            BYTE positions[3];
            BYTE coordinates[8];
            BYTE colors[2];
            memset(positions, 0, sizeof(positions));
            memset(coordinates, 0, sizeof(coordinates));
            memset(colors, 0, sizeof(colors));
            for (token = function + 1; ; token++) {
                if (*token & TOKEN_IS_REGISTER) {
                    DWORD kind = REGISTER_KIND(*token);
                    UINT number = REGISTER_NUMBER(*token);
                    if (kind == REGISTER_KIND_POSITION_OUTPUT) {
                        positions[number] = 1;
                    } else if (kind == REGISTER_KIND_COLOR_OUTPUT) {
                        colors[number] = 1;
                    } else if (kind == REGISTER_KIND_TEXCOORD_OUTPUT) {
                        coordinates[number] = 1;
                    }
                    continue;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_FINISH) {
                    break;
                }
                if (TOKEN_OPCODE(*token) == TOKEN_COMMENT) {
                    token += TOKEN_COMMENT_LENGTH(*token);
                } else if (TOKEN_OPCODE(*token) == TOKEN_DEF
                    || TOKEN_OPCODE(*token) == TOKEN_DEFI
                    || TOKEN_OPCODE(*token) == TOKEN_DEFB) {
                    if (bOld) {
                        token += 5;
                    } else {
                        token += TOKEN_LENGTH(*token);
                    }
                } else if (TOKEN_OPCODE(*token) == TOKEN_DCL) {
                    token++;
                }
            }
            for (i = 0; i < 8; i++) {
                if (coordinates[i]) {
                    if (semantics) {
                        semantics[found].Usage = USAGE_TEXCOORD;
                        semantics[found].UsageIndex = i;
                    }
                    found++;
                }
            }
            for (i = 0; i < 2; i++) {
                if (colors[i]) {
                    if (semantics) {
                        semantics[found].Usage = USAGE_COLOR;
                        semantics[found].UsageIndex = i;
                    }
                    found++;
                }
            }
            for (i = 0; i < 3; i++) {
                if (positions[i]) {
                    if (semantics) {
                        if (i == 0) {
                            semantics[found].Usage = USAGE_POSITION;
                        } else if (i == 2) {
                            semantics[found].Usage = USAGE_PSIZE;
                        } else {
                            semantics[found].Usage = USAGE_FOG;
                        }
                        semantics[found].UsageIndex = 0;
                    }
                    found++;
                }
            }
        }
        break;
    default:
        return D3DXERR_INVALIDDATA;
    }
    *count = found;
    return S_OK;
}

// D3DXGetShaderSamplers: lists the names of the samplers that a pixel shader uses.
HRESULT __stdcall D3DXGetShaderSamplers(const DWORD *function, const char **samplers, UINT *count)
{
    const ConstantTableHeader *table;
    UINT size;
    HRESULT result;
    const ConstantInfo *constants;
    UINT found;
    UINT i;
    if (count) {
        *count = 0;
    }
    DWORD kind = *function & SHADER_KIND_MASK;
    if (kind == SHADER_KIND_EFFECT || kind == SHADER_KIND_VERTEX) {
        result = S_OK;
        goto done;
    }
    if (kind != SHADER_KIND_PIXEL) {
        result = D3DXERR_INVALIDDATA;
        goto done;
    }
    table = NULL;
    result = D3DXFindShaderComment(function, COMMENT_CONSTANTS, (const void **)&table,
        &size);
    if (FAILED(result)) {
        goto done;
    }
    if (!table) {
        result = S_OK;
        goto done;
    }
    if (size < sizeof(ConstantTableHeader)) {
        result = D3DXERR_INVALIDDATA;
        goto done;
    }
    constants = (const ConstantInfo *)((const BYTE *)table
        + table->ConstantInfo);
    if (size < (table->Constants + 1) * sizeof(ConstantInfo)) {
        result = D3DXERR_INVALIDDATA;
        goto done;
    }
    found = 0;
    for (i = 0; i < table->Constants; i++) {
        if (constants[i].RegisterSet == REGISTER_SET_SAMPLER) {
            if (size <= constants[i].Name || found == SAMPLER_COUNT) {
                result = D3DXERR_INVALIDDATA;
                goto done;
            }
            samplers[found] = (const char *)table + constants[i].Name;
            found++;
        }
    }
    if (count) {
        *count = found;
    }
    result = S_OK;
done:
    return result;
}

// D3DXGetShaderConstantTable: gives a copy of the table of constants of a shader. A shader without
// one gets an empty table.
HRESULT __stdcall D3DXGetShaderConstantTable(const DWORD *function, ID3DXConstantTable **table)
{
    if (table) {
        *table = NULL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    if (!table) {
        return D3DERR_INVALIDCALL;
    }
    const void *data;
    UINT size;
    HRESULT result = D3DXFindShaderComment(function, COMMENT_CONSTANTS, &data, &size);
    if (FAILED(result)) {
        return result;
    }
    ConstantTableHeader empty;
    if (result == S_FALSE) {
        memset(&empty, 0, sizeof(empty));
        empty.Size = sizeof(empty);
        empty.Version = *function;
        data = &empty;
        size = sizeof(empty);
    }
    ID3DXConstantTable *copy;
    result = D3DXCreateConstantTable(size, &copy);
    if (FAILED(result)) {
        return result;
    }
    memcpy(copy->GetBufferPointer(), data, size);
    *table = copy;
    return S_OK;
}

// Gives a copy of the places in the source that a shader keeps for a debugger. A shader without
// them gets an empty one. Invented name.
HRESULT __stdcall GetShaderDebugInfo(const DWORD *function, ID3DXBuffer **buffer)
{
    if (buffer) {
        *buffer = NULL;
    }
    if (!function) {
        return D3DERR_INVALIDCALL;
    }
    if (!buffer) {
        return D3DERR_INVALIDCALL;
    }
    const void *data;
    UINT size;
    HRESULT result = D3DXFindShaderComment(function, COMMENT_DEBUG, &data, &size);
    if (FAILED(result)) {
        return result;
    }
    DebugInfo empty;
    if (result == S_FALSE) {
        memset(&empty, 0, sizeof(empty));
        empty.Size = sizeof(empty);
        data = &empty;
        size = sizeof(empty);
    }
    ID3DXBuffer *copy;
    result = D3DXCreateBuffer(size, &copy);
    if (FAILED(result)) {
        return result;
    }
    memcpy(copy->GetBufferPointer(), data, size);
    *buffer = copy;
    return S_OK;
}
