// shader_tokens.h -- D3DX 9: what the tokens of a finished shader tell
//
// The functions have the names of the public Direct3D 9 interface. The other names are invented.
#ifndef CAMPAIGN_LIB_D3DX_SHADER_TOKENS_H
#define CAMPAIGN_LIB_D3DX_SHADER_TOKENS_H

#include "../../core/windows_types.h"

struct ID3DXBuffer;
struct ID3DXConstantTable;

// The first word of a shader: its kind in the upper half and its version in the lower.
#define SHADER_KIND_MASK 0xffff0000
#define SHADER_KIND_VERTEX 0xfffe0000
#define SHADER_KIND_PIXEL 0xffff0000
#define SHADER_KIND_VERTEX_FRAGMENT 0x7ffe0000
#define SHADER_KIND_PIXEL_FRAGMENT 0x7fff0000
#define SHADER_KIND_TEXTURE 0x54580000
#define SHADER_KIND_EFFECT 0x46580000
#define SHADER_VERSION(token) ((token) & 0xffff)
#define SHADER_MAJOR_VERSION(token) (((token) >> 8) & 0xff)
#define SHADER_MINOR_VERSION(token) ((token) & 0xff)

// The word that an instruction starts with. The words behind it that name registers have the
// highest bit set.
#define TOKEN_IS_REGISTER 0x80000000
#define TOKEN_OPCODE(token) ((token) & 0xffff)
#define TOKEN_LENGTH(token) (((token) >> 24) & 0xf)
#define TOKEN_COMMENT_LENGTH(token) (((token) >> 16) & 0x7fff)

// The instructions that hold numbers instead of registers, and those of the first versions that
// read a texture register.
enum TokenOpcode {
    TOKEN_DCL = 0x1f,
    TOKEN_DEFB = 0x2f,
    TOKEN_DEFI = 0x30,
    TOKEN_TEXCOORD = 0x40,
    TOKEN_TEXKILL,
    TOKEN_TEX,
    TOKEN_TEXBEM,
    TOKEN_TEXBEML,
    TOKEN_TEXREG2AR,
    TOKEN_TEXREG2GB,
    TOKEN_TEXM3X2PAD,
    TOKEN_TEXM3X2TEX,
    TOKEN_TEXM3X3PAD,
    TOKEN_TEXM3X3TEX,
    TOKEN_TEXM3X3SPEC = 0x4c,
    TOKEN_TEXM3X3VSPEC,
    TOKEN_DEF = 0x51,
    TOKEN_TEXREG2RGB,
    TOKEN_TEXDP3TEX,
    TOKEN_TEXM3X2DEPTH,
    TOKEN_TEXDP3,
    TOKEN_TEXM3X3,
    TOKEN_TEXDEPTH,
    TOKEN_COMMENT = 0xfffe,
    TOKEN_FINISH = 0xffff
};

// The kind of register that a word names; the bits lie in two places.
#define REGISTER_NUMBER(token) ((token) & 0x7ff)
#define REGISTER_KIND(token) ((token) & 0xf0001800)
#define REGISTER_KIND_INPUT 0x90000000
#define REGISTER_KIND_TEXTURE 0xb0000000
#define REGISTER_KIND_POSITION_OUTPUT 0xc0000000
#define REGISTER_KIND_COLOR_OUTPUT 0xd0000000
#define REGISTER_KIND_TEXCOORD_OUTPUT 0xe0000000
#define REGISTER_KIND_PIXEL_COLOR 0x80000800
#define REGISTER_KIND_PIXEL_DEPTH 0x90000800
#define REGISTER_KIND_SAMPLER 0xa0000800
#define REGISTER_TYPE(token) ((((token) >> 28) & 0x7) | (((token) >> 8) & 0x18))
#define REGISTER_TYPE_INPUT 1
#define REGISTER_TYPE_OUTPUT 6

// What a register holds: the usage, and the number behind it.
struct D3DXSEMANTIC {
    UINT Usage;
    UINT UsageIndex;
};

// The usages of the public interface.
enum TokenUsage {
    USAGE_POSITION = 0,
    USAGE_PSIZE = 4,
    USAGE_TEXCOORD = 5,
    USAGE_COLOR = 10,
    USAGE_FOG = 11,
    USAGE_DEPTH = 12
};

// The comments that hold the table of constants and the places in the source: "CTAB" and "DBUG".
#define COMMENT_CONSTANTS 0x42415443
#define COMMENT_DEBUG 0x47554244

// Success with nothing to show for it.
#ifndef S_FALSE
#define S_FALSE 1
#endif

// The start of a table of constants. The offsets count from here.
struct ConstantTableHeader {
    DWORD Size;
    DWORD Creator;
    DWORD Version;
    DWORD Constants;
    DWORD ConstantInfo;
};

struct ConstantInfo {
    DWORD Name;
    WORD RegisterSet;
    WORD RegisterIndex;
    WORD RegisterCount;
    WORD Reserved;
    DWORD TypeInfo;
    DWORD DefaultValue;
};

#define REGISTER_SET_SAMPLER 3
#define SAMPLER_COUNT 16

extern "C" HRESULT __stdcall D3DXFindShaderComment(const DWORD *function, DWORD fourCC,
    const void **data, UINT *size);                                                 // 0x67c58a
HRESULT __stdcall D3DXGetShaderInputSemantics(const DWORD *function, D3DXSEMANTIC *semantics,
    UINT *count);                                                                   // 0x67c66f
HRESULT __stdcall D3DXGetShaderOutputSemantics(const DWORD *function, D3DXSEMANTIC *semantics,
    UINT *count);                                                                   // 0x67ca27
HRESULT __stdcall D3DXGetShaderSamplers(const DWORD *function, const char **samplers,
    UINT *count);                                                                   // 0x67cd4b
HRESULT __stdcall D3DXGetShaderConstantTable(const DWORD *function,
    ID3DXConstantTable **table);                                                    // 0x67ce00
HRESULT __stdcall GetShaderDebugInfo(const DWORD *function, ID3DXBuffer **buffer);  // 0x67ce9b

#endif // CAMPAIGN_LIB_D3DX_SHADER_TOKENS_H
