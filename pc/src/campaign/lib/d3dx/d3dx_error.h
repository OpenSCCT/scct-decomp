// d3dx_error.h -- the error codes that D3DX returns (public Direct3D 9 interface)
#ifndef CAMPAIGN_LIB_D3DX_D3DX_ERROR_H
#define CAMPAIGN_LIB_D3DX_D3DX_ERROR_H

#include "../../core/windows_com.h"

#ifndef E_NOTIMPL
#define E_NOTIMPL ((HRESULT)0x80004001L)
#endif

#define D3DERR_NOTAVAILABLE ((HRESULT)0x8876086aL)
#define D3DERR_INVALIDCALL ((HRESULT)0x8876086cL)
#define D3DXERR_INVALIDDATA ((HRESULT)0x88760b59L)

#endif
