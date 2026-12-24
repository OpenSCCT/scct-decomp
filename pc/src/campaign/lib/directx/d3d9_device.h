// d3d9_device.h -- the Direct3D 9 interfaces, structures and constants the renderer uses
//
// Slot order, constants and structures are the public Direct3D 9 interface (version 31 or 32).
#ifndef CAMPAIGN_LIB_DIRECTX_D3D9_DEVICE_H
#define CAMPAIGN_LIB_DIRECTX_D3D9_DEVICE_H

#include "../../core/windows_com.h"
#include "../../core/windows_types.h"
#include "d3d9_viewport.h"

typedef unsigned long D3DCOLOR;
typedef struct tagRECT RECT;
typedef struct tagPOINT POINT;
typedef struct HDC__ *HDC;
typedef struct HMONITOR__ *HMONITOR;

enum D3DFORMAT {
    D3DFMT_UNKNOWN = 0,
    D3DFMT_R8G8B8 = 20,
    D3DFMT_A8R8G8B8 = 21,
    D3DFMT_X8R8G8B8 = 22,
    D3DFMT_R5G6B5 = 23,
    D3DFMT_X1R5G5B5 = 24,
    D3DFMT_A1R5G5B5 = 25,
    D3DFMT_A4R4G4B4 = 26,
    D3DFMT_R3G3B2 = 27,
    D3DFMT_A8 = 28,
    D3DFMT_A8R3G3B2 = 29,
    D3DFMT_X4R4G4B4 = 30,
    D3DFMT_G16R16 = 34,
    D3DFMT_A16B16G16R16 = 36,
    D3DFMT_A8P8 = 40,
    D3DFMT_P8 = 41,
    D3DFMT_L8 = 50,
    D3DFMT_A8L8 = 51,
    D3DFMT_A4L4 = 52,
    D3DFMT_V8U8 = 60,
    D3DFMT_L6V5U5 = 61,
    D3DFMT_X8L8V8U8 = 62,
    D3DFMT_Q8W8V8U8 = 63,
    D3DFMT_V16U16 = 64,
    D3DFMT_D16_LOCKABLE = 70,
    D3DFMT_D32 = 71,
    D3DFMT_D15S1 = 73,
    D3DFMT_D24S8 = 75,
    D3DFMT_D24X8 = 77,
    D3DFMT_D24X4S4 = 79,
    D3DFMT_D16 = 80,
    D3DFMT_L16 = 81,
    D3DFMT_INDEX16 = 101,
    D3DFMT_R16F = 111,
    D3DFMT_G16R16F = 112,
    D3DFMT_A16B16G16R16F = 113,
    D3DFMT_R32F = 114,
    D3DFMT_A32B32G32R32F = 116,
    D3DFMT_DXT1 = 0x31545844,
    D3DFMT_DXT3 = 0x33545844,
    D3DFMT_DXT5 = 0x35545844,
    D3DFMT_FORCE_DWORD = 0x7fffffff
};

enum D3DBACKBUFFER_TYPE { D3DBACKBUFFER_TYPE_MONO };

enum D3DMULTISAMPLE_TYPE {
    D3DMULTISAMPLE_NONE = 0,
    D3DMULTISAMPLE_NONMASKABLE = 1,
    D3DMULTISAMPLE_16_SAMPLES = 16
};

enum D3DDEVTYPE {
    D3DDEVTYPE_HAL = 1,
    D3DDEVTYPE_REF = 2
};

enum D3DSWAPEFFECT {
    D3DSWAPEFFECT_DISCARD = 1,
    D3DSWAPEFFECT_FLIP = 2,
    D3DSWAPEFFECT_COPY = 3
};

enum D3DPOOL { D3DPOOL_DEFAULT, D3DPOOL_MANAGED, D3DPOOL_SYSTEMMEM, D3DPOOL_SCRATCH };

enum D3DPRIMITIVETYPE {
    D3DPT_POINTLIST = 1,
    D3DPT_LINELIST = 2,
    D3DPT_LINESTRIP = 3,
    D3DPT_TRIANGLELIST = 4,
    D3DPT_TRIANGLESTRIP = 5,
    D3DPT_TRIANGLEFAN = 6
};

enum D3DRENDERSTATETYPE {
    D3DRS_ZENABLE = 7,
    D3DRS_FILLMODE = 8,
    D3DRS_SHADEMODE = 9,
    D3DRS_ZWRITEENABLE = 14,
    D3DRS_ALPHATESTENABLE = 15,
    D3DRS_LASTPIXEL = 16,
    D3DRS_SRCBLEND = 19,
    D3DRS_DESTBLEND = 20,
    D3DRS_CULLMODE = 22,
    D3DRS_ZFUNC = 23,
    D3DRS_ALPHAREF = 24,
    D3DRS_ALPHAFUNC = 25,
    D3DRS_DITHERENABLE = 26,
    D3DRS_ALPHABLENDENABLE = 27,
    D3DRS_FOGENABLE = 28,
    D3DRS_SPECULARENABLE = 29,
    D3DRS_FOGCOLOR = 34,
    D3DRS_FOGTABLEMODE = 35,
    D3DRS_FOGSTART = 36,
    D3DRS_FOGEND = 37,
    D3DRS_FOGDENSITY = 38,
    D3DRS_RANGEFOGENABLE = 48,
    D3DRS_STENCILENABLE = 52,
    D3DRS_STENCILFAIL = 53,
    D3DRS_STENCILZFAIL = 54,
    D3DRS_STENCILPASS = 55,
    D3DRS_STENCILFUNC = 56,
    D3DRS_STENCILREF = 57,
    D3DRS_STENCILMASK = 58,
    D3DRS_STENCILWRITEMASK = 59,
    D3DRS_TEXTUREFACTOR = 60,
    D3DRS_WRAP0 = 128,
    D3DRS_WRAP1 = 129,
    D3DRS_WRAP2 = 130,
    D3DRS_WRAP3 = 131,
    D3DRS_WRAP4 = 132,
    D3DRS_WRAP5 = 133,
    D3DRS_WRAP6 = 134,
    D3DRS_WRAP7 = 135,
    D3DRS_CLIPPING = 136,
    D3DRS_LIGHTING = 137,
    D3DRS_AMBIENT = 139,
    D3DRS_FOGVERTEXMODE = 140,
    D3DRS_COLORVERTEX = 141,
    D3DRS_LOCALVIEWER = 142,
    D3DRS_NORMALIZENORMALS = 143,
    D3DRS_DIFFUSEMATERIALSOURCE = 145,
    D3DRS_SPECULARMATERIALSOURCE = 146,
    D3DRS_AMBIENTMATERIALSOURCE = 147,
    D3DRS_EMISSIVEMATERIALSOURCE = 148,
    D3DRS_VERTEXBLEND = 151,
    D3DRS_CLIPPLANEENABLE = 152,
    D3DRS_POINTSIZE = 154,
    D3DRS_POINTSIZE_MIN = 155,
    D3DRS_POINTSPRITEENABLE = 156,
    D3DRS_POINTSCALEENABLE = 157,
    D3DRS_POINTSCALE_A = 158,
    D3DRS_POINTSCALE_B = 159,
    D3DRS_POINTSCALE_C = 160,
    D3DRS_MULTISAMPLEANTIALIAS = 161,
    D3DRS_MULTISAMPLEMASK = 162,
    D3DRS_PATCHEDGESTYLE = 163,
    D3DRS_DEBUGMONITORTOKEN = 165,
    D3DRS_POINTSIZE_MAX = 166,
    D3DRS_INDEXEDVERTEXBLENDENABLE = 167,
    D3DRS_COLORWRITEENABLE = 168,
    D3DRS_TWEENFACTOR = 170,
    D3DRS_BLENDOP = 171,
    D3DRS_POSITIONDEGREE = 172,
    D3DRS_NORMALDEGREE = 173,
    D3DRS_SCISSORTESTENABLE = 174,
    D3DRS_SLOPESCALEDEPTHBIAS = 175,
    D3DRS_ANTIALIASEDLINEENABLE = 176,
    D3DRS_MINTESSELLATIONLEVEL = 178,
    D3DRS_MAXTESSELLATIONLEVEL = 179,
    D3DRS_ADAPTIVETESS_X = 180,
    D3DRS_ADAPTIVETESS_Y = 181,
    D3DRS_ADAPTIVETESS_Z = 182,
    D3DRS_ADAPTIVETESS_W = 183,
    D3DRS_ENABLEADAPTIVETESSELLATION = 184,
    D3DRS_TWOSIDEDSTENCILMODE = 185,
    D3DRS_CCW_STENCILFAIL = 186,
    D3DRS_CCW_STENCILZFAIL = 187,
    D3DRS_CCW_STENCILPASS = 188,
    D3DRS_CCW_STENCILFUNC = 189,
    D3DRS_COLORWRITEENABLE1 = 190,
    D3DRS_COLORWRITEENABLE2 = 191,
    D3DRS_COLORWRITEENABLE3 = 192,
    D3DRS_BLENDFACTOR = 193,
    D3DRS_SRGBWRITEENABLE = 194,
    D3DRS_DEPTHBIAS = 195,
    D3DRS_WRAP8 = 198,
    D3DRS_WRAP9 = 199,
    D3DRS_WRAP10 = 200,
    D3DRS_WRAP11 = 201,
    D3DRS_WRAP12 = 202,
    D3DRS_WRAP13 = 203,
    D3DRS_WRAP14 = 204,
    D3DRS_WRAP15 = 205,
    D3DRS_SEPARATEALPHABLENDENABLE = 206,
    D3DRS_SRCBLENDALPHA = 207,
    D3DRS_DESTBLENDALPHA = 208,
    D3DRS_BLENDOPALPHA = 209
};

enum D3DRESOURCETYPE {
    D3DRTYPE_SURFACE = 1,
    D3DRTYPE_VOLUME = 2,
    D3DRTYPE_TEXTURE = 3,
    D3DRTYPE_VOLUMETEXTURE = 4,
    D3DRTYPE_CUBETEXTURE = 5
};

enum D3DTEXTURESTAGESTATETYPE {
    D3DTSS_COLOROP = 1,
    D3DTSS_COLORARG1 = 2,
    D3DTSS_COLORARG2 = 3,
    D3DTSS_ALPHAOP = 4,
    D3DTSS_ALPHAARG1 = 5,
    D3DTSS_ALPHAARG2 = 6,
    D3DTSS_BUMPENVMAT00 = 7,
    D3DTSS_BUMPENVMAT01 = 8,
    D3DTSS_BUMPENVMAT10 = 9,
    D3DTSS_BUMPENVMAT11 = 10,
    D3DTSS_TEXCOORDINDEX = 11,
    D3DTSS_BUMPENVLSCALE = 22,
    D3DTSS_BUMPENVLOFFSET = 23,
    D3DTSS_TEXTURETRANSFORMFLAGS = 24,
    D3DTSS_COLORARG0 = 26,
    D3DTSS_ALPHAARG0 = 27,
    D3DTSS_RESULTARG = 28,
    D3DTSS_CONSTANT = 32
};

enum D3DSAMPLERSTATETYPE {
    D3DSAMP_ADDRESSU = 1,
    D3DSAMP_ADDRESSV = 2,
    D3DSAMP_ADDRESSW = 3,
    D3DSAMP_BORDERCOLOR = 4,
    D3DSAMP_MAGFILTER = 5,
    D3DSAMP_MINFILTER = 6,
    D3DSAMP_MIPFILTER = 7,
    D3DSAMP_MIPMAPLODBIAS = 8,
    D3DSAMP_MAXMIPLEVEL = 9,
    D3DSAMP_MAXANISOTROPY = 10,
    D3DSAMP_SRGBTEXTURE = 11,
    D3DSAMP_ELEMENTINDEX = 12,
    D3DSAMP_DMAPOFFSET = 13
};

enum D3DTRANSFORMSTATETYPE {
    D3DTS_VIEW = 2,
    D3DTS_PROJECTION = 3,
    D3DTS_TEXTURE0 = 16,
    D3DTS_WORLD = 256
};

enum D3DTEXTUREADDRESS {
    D3DTADDRESS_WRAP = 1,
    D3DTADDRESS_MIRROR = 2,
    D3DTADDRESS_CLAMP = 3,
    D3DTADDRESS_BORDER = 4
};

enum D3DTEXTUREOP {
    D3DTOP_DISABLE = 1,
    D3DTOP_SELECTARG1 = 2,
    D3DTOP_SELECTARG2 = 3,
    D3DTOP_MODULATE = 4
};

enum D3DBLEND {
    D3DBLEND_ZERO = 1,
    D3DBLEND_ONE = 2,
    D3DBLEND_SRCCOLOR = 3,
    D3DBLEND_INVSRCCOLOR = 4,
    D3DBLEND_SRCALPHA = 5,
    D3DBLEND_INVSRCALPHA = 6,
    D3DBLEND_DESTALPHA = 7,
    D3DBLEND_INVDESTALPHA = 8,
    D3DBLEND_DESTCOLOR = 9,
    D3DBLEND_INVDESTCOLOR = 10,
    D3DBLEND_SRCALPHASAT = 11,
    D3DBLEND_BLENDFACTOR = 14
};

enum D3DBLENDOP {
    D3DBLENDOP_ADD = 1,
    D3DBLENDOP_SUBTRACT = 2,
    D3DBLENDOP_REVSUBTRACT = 3,
    D3DBLENDOP_MIN = 4,
    D3DBLENDOP_MAX = 5
};

enum D3DTEXTUREFILTERTYPE {
    D3DTEXF_NONE,
    D3DTEXF_POINT,
    D3DTEXF_LINEAR,
    D3DTEXF_ANISOTROPIC
};

enum D3DCUBEMAP_FACES { D3DCUBEMAP_FACE_POSITIVE_X };

enum D3DSHADEMODE {
    D3DSHADE_FLAT = 1,
    D3DSHADE_GOURAUD = 2,
    D3DSHADE_PHONG = 3
};

// The arguments of the texture stages.
#define D3DTA_DIFFUSE 0
#define D3DTA_CURRENT 1
#define D3DTA_TEXTURE 2

#define D3DCREATE_PUREDEVICE 0x10
#define D3DCREATE_SOFTWARE_VERTEXPROCESSING 0x20
#define D3DCREATE_HARDWARE_VERTEXPROCESSING 0x40

// A vendor's depth format of 16 bits that a shader can read: the letters DF16.
#define D3DFMT_DF16 0x36314644

enum D3DTEXTURETRANSFORMFLAGS {
    D3DTTFF_DISABLE = 0,
    D3DTTFF_PROJECTED = 256
};

enum D3DCULL {
    D3DCULL_NONE = 1,
    D3DCULL_CW = 2,
    D3DCULL_CCW = 3
};

enum D3DFILLMODE {
    D3DFILL_POINT = 1,
    D3DFILL_WIREFRAME = 2,
    D3DFILL_SOLID = 3
};

enum D3DCMPFUNC {
    D3DCMP_NEVER = 1,
    D3DCMP_LESS = 2,
    D3DCMP_EQUAL = 3,
    D3DCMP_LESSEQUAL = 4,
    D3DCMP_GREATER = 5,
    D3DCMP_NOTEQUAL = 6,
    D3DCMP_GREATEREQUAL = 7,
    D3DCMP_ALWAYS = 8
};

enum D3DSTENCILOP {
    D3DSTENCILOP_KEEP = 1,
    D3DSTENCILOP_ZERO = 2,
    D3DSTENCILOP_REPLACE = 3,
    D3DSTENCILOP_INCRSAT = 4,
    D3DSTENCILOP_DECRSAT = 5,
    D3DSTENCILOP_INVERT = 6,
    D3DSTENCILOP_INCR = 7,
    D3DSTENCILOP_DECR = 8
};

enum D3DQUERYTYPE {
    D3DQUERYTYPE_EVENT = 8,
    D3DQUERYTYPE_OCCLUSION = 9
};

#define D3DISSUE_END 1
#define D3DISSUE_BEGIN 2
#define D3DGETDATA_FLUSH 1

#define D3DCLEAR_TARGET 1
#define D3DCLEAR_ZBUFFER 2
#define D3DCLEAR_STENCIL 4

#define D3DCOLORWRITEENABLE_RED 1
#define D3DCOLORWRITEENABLE_GREEN 2
#define D3DCOLORWRITEENABLE_BLUE 4
#define D3DCOLORWRITEENABLE_ALPHA 8

#define D3D_SDK_VERSION 31
#define D3DCAPS2_FULLSCREENGAMMA 0x20000
#define D3DPTFILTERCAPS_MAGFANISOTROPIC 0x4000000
#define D3DPTEXTURECAPS_SQUAREONLY 0x20
#define D3DUSAGE_RENDERTARGET 1
#define D3DUSAGE_DEPTHSTENCIL 2
#define D3DUSAGE_WRITEONLY 0x8
#define D3DUSAGE_DYNAMIC 0x200
#define D3DUSAGE_QUERY_FILTER 0x20000
#define D3DUSAGE_QUERY_POSTPIXELSHADER_BLENDING 0x80000

#define D3DLOCK_READONLY 0x10
#define D3DLOCK_NOOVERWRITE 0x1000
#define D3DLOCK_DISCARD 0x2000

#define D3DPTFILTERCAPS_MIPFPOINT 0x10000
#define D3DPTFILTERCAPS_MIPFLINEAR 0x20000
#define D3DPTFILTERCAPS_MINFANISOTROPIC 0x400
#define D3DPTEXTURECAPS_CUBEMAP 0x800
#define D3DPTEXTURECAPS_MIPCUBEMAP 0x10000
#define D3DPMISCCAPS_SEPARATEALPHABLEND 0x20000
#define D3DPMISCCAPS_MRTPOSTPIXELSHADERBLENDING 0x80000
#define D3DPS_VERSION(Major, Minor) (0xffff0000 | ((Major) << 8) | (Minor))

#define D3DERR_DEVICELOST ((HRESULT)0x88760868L)
#define D3DERR_DEVICENOTRESET ((HRESULT)0x88760869L)

struct D3DVSHADERCAPS2_0 {
    DWORD Caps;
    int DynamicFlowControlDepth;
    int NumTemps;
    int StaticFlowControlDepth;
};

struct D3DPSHADERCAPS2_0 {
    DWORD Caps;
    int DynamicFlowControlDepth;
    int NumTemps;
    int StaticFlowControlDepth;
    int NumInstructionSlots;
};

struct D3DCAPS9 {
    D3DDEVTYPE DeviceType;              // 0x00
    UINT AdapterOrdinal;                // 0x04
    DWORD Caps;                         // 0x08
    DWORD Caps2;                        // 0x0c
    DWORD Caps3;                        // 0x10
    DWORD PresentationIntervals;        // 0x14
    DWORD CursorCaps;                   // 0x18
    DWORD DevCaps;                      // 0x1c
    DWORD PrimitiveMiscCaps;            // 0x20
    DWORD RasterCaps;                   // 0x24
    DWORD ZCmpCaps;                     // 0x28
    DWORD SrcBlendCaps;                 // 0x2c
    DWORD DestBlendCaps;                // 0x30
    DWORD AlphaCmpCaps;                 // 0x34
    DWORD ShadeCaps;                    // 0x38
    DWORD TextureCaps;                  // 0x3c
    DWORD TextureFilterCaps;            // 0x40
    DWORD CubeTextureFilterCaps;        // 0x44
    DWORD VolumeTextureFilterCaps;      // 0x48
    DWORD TextureAddressCaps;           // 0x4c
    DWORD VolumeTextureAddressCaps;     // 0x50
    DWORD LineCaps;                     // 0x54
    DWORD MaxTextureWidth;              // 0x58
    DWORD MaxTextureHeight;             // 0x5c
    DWORD MaxVolumeExtent;              // 0x60
    DWORD MaxTextureRepeat;             // 0x64
    DWORD MaxTextureAspectRatio;        // 0x68
    DWORD MaxAnisotropy;                // 0x6c
    float MaxVertexW;                   // 0x70
    float GuardBandLeft;                // 0x74
    float GuardBandTop;                 // 0x78
    float GuardBandRight;               // 0x7c
    float GuardBandBottom;              // 0x80
    float ExtentsAdjust;                // 0x84
    DWORD StencilCaps;                  // 0x88
    DWORD FVFCaps;                      // 0x8c
    DWORD TextureOpCaps;                // 0x90
    DWORD MaxTextureBlendStages;        // 0x94
    DWORD MaxSimultaneousTextures;      // 0x98
    DWORD VertexProcessingCaps;         // 0x9c
    DWORD MaxActiveLights;              // 0xa0
    DWORD MaxUserClipPlanes;            // 0xa4
    DWORD MaxVertexBlendMatrices;       // 0xa8
    DWORD MaxVertexBlendMatrixIndex;    // 0xac
    float MaxPointSize;                 // 0xb0
    DWORD MaxPrimitiveCount;            // 0xb4
    DWORD MaxVertexIndex;               // 0xb8
    DWORD MaxStreams;                   // 0xbc
    DWORD MaxStreamStride;              // 0xc0
    DWORD VertexShaderVersion;          // 0xc4
    DWORD MaxVertexShaderConst;         // 0xc8
    DWORD PixelShaderVersion;           // 0xcc
    float PixelShader1xMaxValue;        // 0xd0
    DWORD DevCaps2;                     // 0xd4
    float MaxNpatchTessellationLevel;   // 0xd8
    DWORD Reserved5;                    // 0xdc
    UINT MasterAdapterOrdinal;          // 0xe0
    UINT AdapterOrdinalInGroup;         // 0xe4
    UINT NumberOfAdaptersInGroup;       // 0xe8
    DWORD DeclTypes;                    // 0xec
    DWORD NumSimultaneousRTs;           // 0xf0
    DWORD StretchRectFilterCaps;        // 0xf4
    D3DVSHADERCAPS2_0 VS20Caps;         // 0xf8
    D3DPSHADERCAPS2_0 PS20Caps;         // 0x108
    DWORD VertexTextureFilterCaps;      // 0x11c
    DWORD MaxVShaderInstructionsExecuted;       // 0x120
    DWORD MaxPShaderInstructionsExecuted;       // 0x124
    DWORD MaxVertexShader30InstructionSlots;    // 0x128
    DWORD MaxPixelShader30InstructionSlots;     // 0x12c
};

struct D3DADAPTER_IDENTIFIER9 {
    char Driver[512];
    char Description[512];
    char DeviceName[32];
    DWORD DriverVersionLowPart;
    DWORD DriverVersionHighPart;
    DWORD VendorId;
    DWORD DeviceId;
    DWORD SubSysId;
    DWORD Revision;
    GUID DeviceIdentifier;
    DWORD WHQLLevel;
};

struct D3DDISPLAYMODE {
    UINT Width;
    UINT Height;
    UINT RefreshRate;
    D3DFORMAT Format;
};

#define D3DPRESENT_INTERVAL_ONE 1
#define D3DPRESENT_INTERVAL_IMMEDIATE 0x80000000
#define D3DPRESENTFLAG_LOCKABLE_BACKBUFFER 1

struct D3DPRESENT_PARAMETERS {
    UINT BackBufferWidth;
    UINT BackBufferHeight;
    D3DFORMAT BackBufferFormat;
    UINT BackBufferCount;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    DWORD MultiSampleQuality;
    D3DSWAPEFFECT SwapEffect;
    HWND hDeviceWindow;
    BOOL Windowed;
    BOOL EnableAutoDepthStencil;
    D3DFORMAT AutoDepthStencilFormat;
    DWORD Flags;
    UINT FullScreen_RefreshRateInHz;
    UINT PresentationInterval;
};

struct D3DCOLORVALUE {
    float r;
    float g;
    float b;
    float a;
};

struct D3DVECTOR {
    float x;
    float y;
    float z;
};

struct D3DMATRIX {
    float m[4][4];
};

struct D3DLIGHT9 {
    DWORD Type;                         // 0x00
    D3DCOLORVALUE Diffuse;              // 0x04
    D3DCOLORVALUE Specular;             // 0x14
    D3DCOLORVALUE Ambient;              // 0x24
    D3DVECTOR Position;                 // 0x34
    D3DVECTOR Direction;                // 0x40
    float Range;                        // 0x4c
    float Falloff;                      // 0x50
    float Attenuation0;                 // 0x54
    float Attenuation1;                 // 0x58
    float Attenuation2;                 // 0x5c
    float Theta;                        // 0x60
    float Phi;                          // 0x64
};

struct D3DSURFACE_DESC {
    D3DFORMAT Format;
    D3DRESOURCETYPE Type;
    DWORD Usage;
    D3DPOOL Pool;
    D3DMULTISAMPLE_TYPE MultiSampleType;
    DWORD MultiSampleQuality;
    UINT Width;
    UINT Height;
};

struct D3DMATERIAL9 {
    D3DCOLORVALUE Diffuse;
    D3DCOLORVALUE Ambient;
    D3DCOLORVALUE Specular;
    D3DCOLORVALUE Emissive;
    float Power;
};

struct D3DLOCKED_RECT {
    int Pitch;
    void *pBits;
};

struct D3DLOCKED_BOX {
    int RowPitch;
    int SlicePitch;
    void *pBits;
};

struct D3DVERTEXELEMENT9 {
    unsigned short Stream;
    unsigned short Offset;
    BYTE Type;
    BYTE Method;
    BYTE Usage;
    BYTE UsageIndex;
};

struct D3DGAMMARAMP {
    unsigned short red[256];
    unsigned short green[256];
    unsigned short blue[256];
};

struct D3DBOX;
struct D3DCLIPSTATUS9;
struct D3DDEVICE_CREATION_PARAMETERS;
struct D3DINDEXBUFFER_DESC;
struct D3DRASTER_STATUS;
struct D3DRECT {
    LONG x1, y1, x2, y2;
};
struct D3DRECTPATCH_INFO;
struct D3DTRIPATCH_INFO;
struct D3DVERTEXBUFFER_DESC;
struct D3DVOLUME_DESC;
struct RGNDATA;
struct PALETTEENTRY;
enum D3DSTATEBLOCKTYPE { D3DSBT_ALL = 1 };

struct IDirect3D9;
struct IDirect3DDevice9;
struct IDirect3DStateBlock9;
struct IDirect3DSurface9;
struct IDirect3DSwapChain9;
struct IDirect3DVolume9;

struct IDirect3DResource9 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice9 **Device) = 0;
    virtual HRESULT __stdcall SetPrivateData(const GUID &Guid, const void *Data, DWORD Size,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(const GUID &Guid, void *Data, DWORD *Size) = 0;
    virtual HRESULT __stdcall FreePrivateData(const GUID &Guid) = 0;
    virtual DWORD __stdcall SetPriority(DWORD Priority) = 0;
    virtual DWORD __stdcall GetPriority() = 0;
    virtual void __stdcall PreLoad() = 0;
    virtual D3DRESOURCETYPE __stdcall GetType() = 0;
};

struct IDirect3DBaseTexture9 : public IDirect3DResource9 {
    virtual DWORD __stdcall SetLOD(DWORD Lod) = 0;
    virtual DWORD __stdcall GetLOD() = 0;
    virtual DWORD __stdcall GetLevelCount() = 0;
    virtual HRESULT __stdcall SetAutoGenFilterType(D3DTEXTUREFILTERTYPE Filter) = 0;
    virtual D3DTEXTUREFILTERTYPE __stdcall GetAutoGenFilterType() = 0;
    virtual void __stdcall GenerateMipSubLevels() = 0;
};

struct IDirect3DTexture9 : public IDirect3DBaseTexture9 {
    virtual HRESULT __stdcall GetLevelDesc(UINT Level, D3DSURFACE_DESC *Desc) = 0;
    virtual HRESULT __stdcall GetSurfaceLevel(UINT Level, IDirect3DSurface9 **Surface) = 0;
    virtual HRESULT __stdcall LockRect(UINT Level, D3DLOCKED_RECT *LockedRect, const RECT *Rect,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall UnlockRect(UINT Level) = 0;
    virtual HRESULT __stdcall AddDirtyRect(const RECT *DirtyRect) = 0;
};

struct IDirect3DVolumeTexture9 : public IDirect3DBaseTexture9 {
    virtual HRESULT __stdcall GetLevelDesc(UINT Level, D3DVOLUME_DESC *Desc) = 0;
    virtual HRESULT __stdcall GetVolumeLevel(UINT Level, IDirect3DVolume9 **Volume) = 0;
    virtual HRESULT __stdcall LockBox(UINT Level, D3DLOCKED_BOX *LockedVolume, const D3DBOX *Box,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall UnlockBox(UINT Level) = 0;
    virtual HRESULT __stdcall AddDirtyBox(const D3DBOX *DirtyBox) = 0;
};

struct IDirect3DCubeTexture9 : public IDirect3DBaseTexture9 {
    virtual HRESULT __stdcall GetLevelDesc(UINT Level, D3DSURFACE_DESC *Desc) = 0;
    virtual HRESULT __stdcall GetCubeMapSurface(D3DCUBEMAP_FACES Face, UINT Level,
        IDirect3DSurface9 **Surface) = 0;
    virtual HRESULT __stdcall LockRect(D3DCUBEMAP_FACES Face, UINT Level,
        D3DLOCKED_RECT *LockedRect, const RECT *Rect, DWORD Flags) = 0;
    virtual HRESULT __stdcall UnlockRect(D3DCUBEMAP_FACES Face, UINT Level) = 0;
    virtual HRESULT __stdcall AddDirtyRect(D3DCUBEMAP_FACES Face, const RECT *DirtyRect) = 0;
};

struct IDirect3DVertexBuffer9 : public IDirect3DResource9 {
    virtual HRESULT __stdcall Lock(UINT Offset, UINT Size, void **Data, DWORD Flags) = 0;
    virtual HRESULT __stdcall Unlock() = 0;
    virtual HRESULT __stdcall GetDesc(D3DVERTEXBUFFER_DESC *Desc) = 0;
};

struct IDirect3DIndexBuffer9 : public IDirect3DResource9 {
    virtual HRESULT __stdcall Lock(UINT Offset, UINT Size, void **Data, DWORD Flags) = 0;
    virtual HRESULT __stdcall Unlock() = 0;
    virtual HRESULT __stdcall GetDesc(D3DINDEXBUFFER_DESC *Desc) = 0;
};

struct IDirect3DSurface9 : public IDirect3DResource9 {
    virtual HRESULT __stdcall GetContainer(const GUID &InterfaceId, void **Container) = 0;
    virtual HRESULT __stdcall GetDesc(D3DSURFACE_DESC *Desc) = 0;
    virtual HRESULT __stdcall LockRect(D3DLOCKED_RECT *LockedRect, const RECT *Rect,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall UnlockRect() = 0;
    virtual HRESULT __stdcall GetDC(HDC *DeviceContext) = 0;
    virtual HRESULT __stdcall ReleaseDC(HDC DeviceContext) = 0;
};

struct IDirect3DVertexShader9 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice9 **Device) = 0;
    virtual HRESULT __stdcall GetFunction(void *Data, UINT *Size) = 0;
};

struct IDirect3DPixelShader9 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice9 **Device) = 0;
    virtual HRESULT __stdcall GetFunction(void *Data, UINT *Size) = 0;
};

struct IDirect3DVertexDeclaration9 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice9 **Device) = 0;
    virtual HRESULT __stdcall GetDeclaration(D3DVERTEXELEMENT9 *Elements, UINT *Count) = 0;
};

struct IDirect3DQuery9 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice9 **Device) = 0;
    virtual D3DQUERYTYPE __stdcall GetType() = 0;
    virtual DWORD __stdcall GetDataSize() = 0;
    virtual HRESULT __stdcall Issue(DWORD Flags) = 0;
    virtual HRESULT __stdcall GetData(void *Data, DWORD Size, DWORD Flags) = 0;
};

struct IDirect3DDevice9 : public IUnknown {
    virtual HRESULT __stdcall TestCooperativeLevel() = 0;
    virtual UINT __stdcall GetAvailableTextureMem() = 0;
    virtual HRESULT __stdcall EvictManagedResources() = 0;
    virtual HRESULT __stdcall GetDirect3D(IDirect3D9 **Direct3D) = 0;
    virtual HRESULT __stdcall GetDeviceCaps(D3DCAPS9 *Caps) = 0;
    virtual HRESULT __stdcall GetDisplayMode(UINT SwapChain, D3DDISPLAYMODE *Mode) = 0;
    virtual HRESULT __stdcall GetCreationParameters(D3DDEVICE_CREATION_PARAMETERS *Parameters) = 0;
    virtual HRESULT __stdcall SetCursorProperties(UINT XHotSpot, UINT YHotSpot,
        IDirect3DSurface9 *CursorBitmap) = 0;
    virtual void __stdcall SetCursorPosition(int X, int Y, DWORD Flags) = 0;
    virtual BOOL __stdcall ShowCursor(BOOL Show) = 0;
    virtual HRESULT __stdcall CreateAdditionalSwapChain(D3DPRESENT_PARAMETERS *Parameters,
        IDirect3DSwapChain9 **SwapChain) = 0;
    virtual HRESULT __stdcall GetSwapChain(UINT Index, IDirect3DSwapChain9 **SwapChain) = 0;
    virtual UINT __stdcall GetNumberOfSwapChains() = 0;
    virtual HRESULT __stdcall Reset(D3DPRESENT_PARAMETERS *Parameters) = 0;
    virtual HRESULT __stdcall Present(const RECT *SourceRect, const RECT *DestRect,
        HWND DestWindow, const RGNDATA *DirtyRegion) = 0;
    virtual HRESULT __stdcall GetBackBuffer(UINT SwapChain, UINT Index, D3DBACKBUFFER_TYPE Type,
        IDirect3DSurface9 **Surface) = 0;
    virtual HRESULT __stdcall GetRasterStatus(UINT SwapChain, D3DRASTER_STATUS *Status) = 0;
    virtual HRESULT __stdcall SetDialogBoxMode(BOOL Enable) = 0;
    virtual void __stdcall SetGammaRamp(UINT SwapChain, DWORD Flags, const D3DGAMMARAMP *Ramp) = 0;
    virtual void __stdcall GetGammaRamp(UINT SwapChain, D3DGAMMARAMP *Ramp) = 0;
    virtual HRESULT __stdcall CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage,
        D3DFORMAT Format, D3DPOOL Pool, IDirect3DTexture9 **Texture, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall CreateVolumeTexture(UINT Width, UINT Height, UINT Depth,
        UINT Levels, DWORD Usage, D3DFORMAT Format, D3DPOOL Pool,
        IDirect3DVolumeTexture9 **Texture, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall CreateCubeTexture(UINT EdgeLength, UINT Levels, DWORD Usage,
        D3DFORMAT Format, D3DPOOL Pool, IDirect3DCubeTexture9 **Texture, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall CreateVertexBuffer(UINT Length, DWORD Usage, DWORD FVF,
        D3DPOOL Pool, IDirect3DVertexBuffer9 **Buffer, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall CreateIndexBuffer(UINT Length, DWORD Usage, D3DFORMAT Format,
        D3DPOOL Pool, IDirect3DIndexBuffer9 **Buffer, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall CreateRenderTarget(UINT Width, UINT Height, D3DFORMAT Format,
        D3DMULTISAMPLE_TYPE MultiSample, DWORD MultiSampleQuality, BOOL Lockable,
        IDirect3DSurface9 **Surface, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall CreateDepthStencilSurface(UINT Width, UINT Height, D3DFORMAT Format,
        D3DMULTISAMPLE_TYPE MultiSample, DWORD MultiSampleQuality, BOOL Discard,
        IDirect3DSurface9 **Surface, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall UpdateSurface(IDirect3DSurface9 *Source, const RECT *SourceRect,
        IDirect3DSurface9 *Dest, const POINT *DestPoint) = 0;
    virtual HRESULT __stdcall UpdateTexture(IDirect3DBaseTexture9 *Source,
        IDirect3DBaseTexture9 *Dest) = 0;
    virtual HRESULT __stdcall GetRenderTargetData(IDirect3DSurface9 *RenderTarget,
        IDirect3DSurface9 *Dest) = 0;
    virtual HRESULT __stdcall GetFrontBufferData(UINT SwapChain, IDirect3DSurface9 *Dest) = 0;
    virtual HRESULT __stdcall StretchRect(IDirect3DSurface9 *Source, const RECT *SourceRect,
        IDirect3DSurface9 *Dest, const RECT *DestRect, D3DTEXTUREFILTERTYPE Filter) = 0;
    virtual HRESULT __stdcall ColorFill(IDirect3DSurface9 *Surface, const RECT *Rect,
        D3DCOLOR Color) = 0;
    virtual HRESULT __stdcall CreateOffscreenPlainSurface(UINT Width, UINT Height,
        D3DFORMAT Format, D3DPOOL Pool, IDirect3DSurface9 **Surface, HANDLE *SharedHandle) = 0;
    virtual HRESULT __stdcall SetRenderTarget(DWORD Index, IDirect3DSurface9 *RenderTarget) = 0;
    virtual HRESULT __stdcall GetRenderTarget(DWORD Index, IDirect3DSurface9 **RenderTarget) = 0;
    virtual HRESULT __stdcall SetDepthStencilSurface(IDirect3DSurface9 *Surface) = 0;
    virtual HRESULT __stdcall GetDepthStencilSurface(IDirect3DSurface9 **Surface) = 0;
    virtual HRESULT __stdcall BeginScene() = 0;
    virtual HRESULT __stdcall EndScene() = 0;
    virtual HRESULT __stdcall Clear(DWORD Count, const D3DRECT *Rects, DWORD Flags,
        D3DCOLOR Color, float Z, DWORD Stencil) = 0;
    virtual HRESULT __stdcall SetTransform(D3DTRANSFORMSTATETYPE State,
        const D3DMATRIX *Matrix) = 0;
    virtual HRESULT __stdcall GetTransform(D3DTRANSFORMSTATETYPE State, D3DMATRIX *Matrix) = 0;
    virtual HRESULT __stdcall MultiplyTransform(D3DTRANSFORMSTATETYPE State,
        const D3DMATRIX *Matrix) = 0;
    virtual HRESULT __stdcall SetViewport(const D3DVIEWPORT9 *Viewport) = 0;
    virtual HRESULT __stdcall GetViewport(D3DVIEWPORT9 *Viewport) = 0;
    virtual HRESULT __stdcall SetMaterial(const D3DMATERIAL9 *Material) = 0;
    virtual HRESULT __stdcall GetMaterial(D3DMATERIAL9 *Material) = 0;
    virtual HRESULT __stdcall SetLight(DWORD Index, const D3DLIGHT9 *Light) = 0;
    virtual HRESULT __stdcall GetLight(DWORD Index, D3DLIGHT9 *Light) = 0;
    virtual HRESULT __stdcall LightEnable(DWORD Index, BOOL Enable) = 0;
    virtual HRESULT __stdcall GetLightEnable(DWORD Index, BOOL *Enable) = 0;
    virtual HRESULT __stdcall SetClipPlane(DWORD Index, const float *Plane) = 0;
    virtual HRESULT __stdcall GetClipPlane(DWORD Index, float *Plane) = 0;
    virtual HRESULT __stdcall SetRenderState(D3DRENDERSTATETYPE State, DWORD Value) = 0;
    virtual HRESULT __stdcall GetRenderState(D3DRENDERSTATETYPE State, DWORD *Value) = 0;
    virtual HRESULT __stdcall CreateStateBlock(D3DSTATEBLOCKTYPE Type,
        IDirect3DStateBlock9 **StateBlock) = 0;
    virtual HRESULT __stdcall BeginStateBlock() = 0;
    virtual HRESULT __stdcall EndStateBlock(IDirect3DStateBlock9 **StateBlock) = 0;
    virtual HRESULT __stdcall SetClipStatus(const D3DCLIPSTATUS9 *Status) = 0;
    virtual HRESULT __stdcall GetClipStatus(D3DCLIPSTATUS9 *Status) = 0;
    virtual HRESULT __stdcall GetTexture(DWORD Stage, IDirect3DBaseTexture9 **Texture) = 0;
    virtual HRESULT __stdcall SetTexture(DWORD Stage, IDirect3DBaseTexture9 *Texture) = 0;
    virtual HRESULT __stdcall GetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type,
        DWORD *Value) = 0;
    virtual HRESULT __stdcall SetTextureStageState(DWORD Stage, D3DTEXTURESTAGESTATETYPE Type,
        DWORD Value) = 0;
    virtual HRESULT __stdcall GetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type,
        DWORD *Value) = 0;
    virtual HRESULT __stdcall SetSamplerState(DWORD Sampler, D3DSAMPLERSTATETYPE Type,
        DWORD Value) = 0;
    virtual HRESULT __stdcall ValidateDevice(DWORD *NumPasses) = 0;
    virtual HRESULT __stdcall SetPaletteEntries(UINT Palette, const PALETTEENTRY *Entries) = 0;
    virtual HRESULT __stdcall GetPaletteEntries(UINT Palette, PALETTEENTRY *Entries) = 0;
    virtual HRESULT __stdcall SetCurrentTexturePalette(UINT Palette) = 0;
    virtual HRESULT __stdcall GetCurrentTexturePalette(UINT *Palette) = 0;
    virtual HRESULT __stdcall SetScissorRect(const RECT *Rect) = 0;
    virtual HRESULT __stdcall GetScissorRect(RECT *Rect) = 0;
    virtual HRESULT __stdcall SetSoftwareVertexProcessing(BOOL Software) = 0;
    virtual BOOL __stdcall GetSoftwareVertexProcessing() = 0;
    virtual HRESULT __stdcall SetNPatchMode(float Segments) = 0;
    virtual float __stdcall GetNPatchMode() = 0;
    virtual HRESULT __stdcall DrawPrimitive(D3DPRIMITIVETYPE Type, UINT StartVertex,
        UINT PrimitiveCount) = 0;
    virtual HRESULT __stdcall DrawIndexedPrimitive(D3DPRIMITIVETYPE Type, int BaseVertexIndex,
        UINT MinVertexIndex, UINT NumVertices, UINT StartIndex, UINT PrimitiveCount) = 0;
    virtual HRESULT __stdcall DrawPrimitiveUP(D3DPRIMITIVETYPE Type, UINT PrimitiveCount,
        const void *Vertices, UINT Stride) = 0;
    virtual HRESULT __stdcall DrawIndexedPrimitiveUP(D3DPRIMITIVETYPE Type, UINT MinVertexIndex,
        UINT NumVertices, UINT PrimitiveCount, const void *Indices, D3DFORMAT IndexFormat,
        const void *Vertices, UINT Stride) = 0;
    virtual HRESULT __stdcall ProcessVertices(UINT SourceStart, UINT DestIndex, UINT Count,
        IDirect3DVertexBuffer9 *Dest, IDirect3DVertexDeclaration9 *Declaration, DWORD Flags) = 0;
    virtual HRESULT __stdcall CreateVertexDeclaration(const D3DVERTEXELEMENT9 *Elements,
        IDirect3DVertexDeclaration9 **Declaration) = 0;
    virtual HRESULT __stdcall SetVertexDeclaration(IDirect3DVertexDeclaration9 *Declaration) = 0;
    virtual HRESULT __stdcall GetVertexDeclaration(IDirect3DVertexDeclaration9 **Declaration) = 0;
    virtual HRESULT __stdcall SetFVF(DWORD FVF) = 0;
    virtual HRESULT __stdcall GetFVF(DWORD *FVF) = 0;
    virtual HRESULT __stdcall CreateVertexShader(const DWORD *Function,
        IDirect3DVertexShader9 **Shader) = 0;
    virtual HRESULT __stdcall SetVertexShader(IDirect3DVertexShader9 *Shader) = 0;
    virtual HRESULT __stdcall GetVertexShader(IDirect3DVertexShader9 **Shader) = 0;
    virtual HRESULT __stdcall SetVertexShaderConstantF(UINT Start, const float *Data,
        UINT Count) = 0;
    virtual HRESULT __stdcall GetVertexShaderConstantF(UINT Start, float *Data, UINT Count) = 0;
    virtual HRESULT __stdcall SetVertexShaderConstantI(UINT Start, const int *Data, UINT Count) = 0;
    virtual HRESULT __stdcall GetVertexShaderConstantI(UINT Start, int *Data, UINT Count) = 0;
    virtual HRESULT __stdcall SetVertexShaderConstantB(UINT Start, const BOOL *Data,
        UINT Count) = 0;
    virtual HRESULT __stdcall GetVertexShaderConstantB(UINT Start, BOOL *Data, UINT Count) = 0;
    virtual HRESULT __stdcall SetStreamSource(UINT Stream, IDirect3DVertexBuffer9 *Buffer,
        UINT Offset, UINT Stride) = 0;
    virtual HRESULT __stdcall GetStreamSource(UINT Stream, IDirect3DVertexBuffer9 **Buffer,
        UINT *Offset, UINT *Stride) = 0;
    virtual HRESULT __stdcall SetStreamSourceFreq(UINT Stream, UINT Setting) = 0;
    virtual HRESULT __stdcall GetStreamSourceFreq(UINT Stream, UINT *Setting) = 0;
    virtual HRESULT __stdcall SetIndices(IDirect3DIndexBuffer9 *Buffer) = 0;
    virtual HRESULT __stdcall GetIndices(IDirect3DIndexBuffer9 **Buffer) = 0;
    virtual HRESULT __stdcall CreatePixelShader(const DWORD *Function,
        IDirect3DPixelShader9 **Shader) = 0;
    virtual HRESULT __stdcall SetPixelShader(IDirect3DPixelShader9 *Shader) = 0;
    virtual HRESULT __stdcall GetPixelShader(IDirect3DPixelShader9 **Shader) = 0;
    virtual HRESULT __stdcall SetPixelShaderConstantF(UINT Start, const float *Data,
        UINT Count) = 0;
    virtual HRESULT __stdcall GetPixelShaderConstantF(UINT Start, float *Data, UINT Count) = 0;
    virtual HRESULT __stdcall SetPixelShaderConstantI(UINT Start, const int *Data, UINT Count) = 0;
    virtual HRESULT __stdcall GetPixelShaderConstantI(UINT Start, int *Data, UINT Count) = 0;
    virtual HRESULT __stdcall SetPixelShaderConstantB(UINT Start, const BOOL *Data, UINT Count) = 0;
    virtual HRESULT __stdcall GetPixelShaderConstantB(UINT Start, BOOL *Data, UINT Count) = 0;
    virtual HRESULT __stdcall DrawRectPatch(UINT Handle, const float *NumSegs,
        const D3DRECTPATCH_INFO *Info) = 0;
    virtual HRESULT __stdcall DrawTriPatch(UINT Handle, const float *NumSegs,
        const D3DTRIPATCH_INFO *Info) = 0;
    virtual HRESULT __stdcall DeletePatch(UINT Handle) = 0;
    virtual HRESULT __stdcall CreateQuery(D3DQUERYTYPE Type, IDirect3DQuery9 **Query) = 0;
};

struct IDirect3D9 : public IUnknown {
    virtual HRESULT __stdcall RegisterSoftwareDevice(void *Initialize) = 0;
    virtual UINT __stdcall GetAdapterCount() = 0;
    virtual HRESULT __stdcall GetAdapterIdentifier(UINT Adapter, DWORD Flags,
        D3DADAPTER_IDENTIFIER9 *Identifier) = 0;
    virtual UINT __stdcall GetAdapterModeCount(UINT Adapter, D3DFORMAT Format) = 0;
    virtual HRESULT __stdcall EnumAdapterModes(UINT Adapter, D3DFORMAT Format, UINT Mode,
        D3DDISPLAYMODE *DisplayMode) = 0;
    virtual HRESULT __stdcall GetAdapterDisplayMode(UINT Adapter, D3DDISPLAYMODE *Mode) = 0;
    virtual HRESULT __stdcall CheckDeviceType(UINT Adapter, D3DDEVTYPE Type,
        D3DFORMAT AdapterFormat, D3DFORMAT BackBufferFormat, BOOL Windowed) = 0;
    virtual HRESULT __stdcall CheckDeviceFormat(UINT Adapter, D3DDEVTYPE Type,
        D3DFORMAT AdapterFormat, DWORD Usage, D3DRESOURCETYPE ResourceType,
        D3DFORMAT CheckFormat) = 0;
    virtual HRESULT __stdcall CheckDeviceMultiSampleType(UINT Adapter, D3DDEVTYPE Type,
        D3DFORMAT SurfaceFormat, BOOL Windowed, D3DMULTISAMPLE_TYPE MultiSampleType,
        DWORD *QualityLevels) = 0;
    virtual HRESULT __stdcall CheckDepthStencilMatch(UINT Adapter, D3DDEVTYPE Type,
        D3DFORMAT AdapterFormat, D3DFORMAT RenderTargetFormat, D3DFORMAT DepthStencilFormat) = 0;
    virtual HRESULT __stdcall CheckDeviceFormatConversion(UINT Adapter, D3DDEVTYPE Type,
        D3DFORMAT SourceFormat, D3DFORMAT TargetFormat) = 0;
    virtual HRESULT __stdcall GetDeviceCaps(UINT Adapter, D3DDEVTYPE Type, D3DCAPS9 *Caps) = 0;
    virtual HMONITOR __stdcall GetAdapterMonitor(UINT Adapter) = 0;
    virtual HRESULT __stdcall CreateDevice(UINT Adapter, D3DDEVTYPE Type, HWND FocusWindow,
        DWORD BehaviorFlags, D3DPRESENT_PARAMETERS *Parameters, IDirect3DDevice9 **Device) = 0;
};

#endif // CAMPAIGN_LIB_DIRECTX_D3D9_DEVICE_H
