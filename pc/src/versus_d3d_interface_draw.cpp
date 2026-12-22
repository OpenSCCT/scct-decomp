// versus_d3d_interface_draw.cpp -- the functions of the Direct3D render interface that hand a pass
// of the material to the device, bind index buffers, draw, and find what lies under the mouse
#include "versus_build.h"
#include "versus_d3d_interface.h"

extern "C" FMatrix *__stdcall D3DXMatrixTranspose(FMatrix *Out, const FMatrix *In);

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

// Hands one pass of a material to the deferred device state.
void FD3DRenderInterface::SetMaterialState(FD3DMaterialState *State, DWORD CullMode)
{
    if (CurrentState->CommittedPass == State) {
        return;
    }

    RenDev->DeferredState.AlphaBlendEnable = State->AlphaBlending != 0;
    RenDev->DeferredState.AlphaRef = State->AlphaRef;
    RenDev->DeferredState.AlphaTestEnable = State->AlphaTest != 0;
    switch (State->FillMode) {
    case 0:
    case 2:
        RenDev->DeferredState.FillMode = State->FillMode ? D3DFILL_SOLID : D3DFILL_WIREFRAME;
        RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_MODULATE;
        break;
    case 1:
        RenDev->DeferredState.Stages[0].ColorOp = D3DTOP_SELECTARG2;
        RenDev->DeferredState.FillMode = D3DFILL_SOLID;
        break;
    }

    DWORD ZFunc;
    switch (State->ZTest) {
    case 1:
        ZFunc = D3DCMP_LESSEQUAL;
        break;
    case 2:
        ZFunc = D3DCMP_EQUAL;
        break;
    case 3:
        ZFunc = D3DCMP_GREATEREQUAL;
        break;
    default:
        ZFunc = D3DCMP_ALWAYS;
        break;
    }
    RenDev->DeferredState.ZFunc = ZFunc;
    RenDev->DeferredState.ZWriteEnable = State->ZWrite != 0;
    RenDev->DeferredState.CullMode = State->TwoSided ? D3DCULL_NONE : CullMode;
    RenDev->DeferredState.SrcBlend = State->SrcBlend;
    RenDev->DeferredState.DestBlend = State->DestBlend;
    RenDev->DeferredState.TextureFactor = State->TextureFactor;

    UBOOL UseFixedFunction = !Setup->UsesVertexShader();
    DWORD i;
    for (i = 0; (INT)i < State->StagesUsed; i++) {
        if (State->Stages[i].Texture) {
            if (State->Stages[i].Texture->CubeTexture) {
                RenDev->DeferredState.Textures[i] = State->Stages[i].Texture->CubeTexture;
            } else {
                RenDev->DeferredState.Textures[i] = State->Stages[i].Texture->Texture;
            }
        } else {
            RenDev->DeferredState.Textures[i] = 0;
        }
        RenDev->DeferredState.Stages[i].AddressU = State->Stages[i].AddressU;
        RenDev->DeferredState.Stages[i].AddressV = State->Stages[i].AddressV;
        RenDev->DeferredState.Stages[i].AddressW = State->Stages[i].AddressW;
        if (State->Stages[i].MipBias < -100.0f) {
            State->Stages[i].MipBias = RenDev->DefaultTexMipBias;
        }
        RenDev->DeferredState.Stages[i].MipBias = State->Stages[i].MipBias;
        RenDev->DeferredState.Stages[i].ColorOp = State->Stages[i].ColorOp;
        RenDev->DeferredState.Stages[i].AlphaOp = State->Stages[i].AlphaOp;
        RenDev->DeferredState.Stages[i].ColorArg0 = State->Stages[i].ColorArg0;
        RenDev->DeferredState.Stages[i].ColorArg1 = State->Stages[i].ColorArg1;
        RenDev->DeferredState.Stages[i].ColorArg2 = State->Stages[i].ColorArg2;
        RenDev->DeferredState.Stages[i].AlphaArg1 = State->Stages[i].AlphaArg1;
        RenDev->DeferredState.Stages[i].AlphaArg2 = State->Stages[i].AlphaArg2;
        if (UseFixedFunction) {
            RenDev->DeferredState.Stages[i].TexCoordIndex = State->Stages[i].TexCoordIndex;
            if (State->Stages[i].UseMatrix) {
                RenDev->DeferredState.Stages[i].TextureTransformFlags =
                    State->Stages[i].TextureTransformFlags;
                RenDev->DeferredState.SetMatrix(i, &State->Stages[i].Matrix);
            } else {
                RenDev->DeferredState.Stages[i].TextureTransformFlags = 0;
            }
        } else {
            RenDev->DeferredState.Stages[i].TexCoordIndex = i;
            RenDev->DeferredState.Stages[i].TextureTransformFlags =
                State->Stages[i].TextureTransformFlags;
            if (State->Stages[i].UseMatrix) {
                FMatrix Transposed;
                D3DXMatrixTranspose(&Transposed, &State->Stages[i].Matrix);
                RenDev->Direct3DDevice8->SetVertexShaderConstant(12 + i * 4, &Transposed, 4);
            }
        }
    }

    i = State->StagesUsed;
    if ((INT)i < 8) {
        State->Stages[i].ColorOp = D3DTOP_DISABLE;
        State->Stages[i].AlphaOp = D3DTOP_DISABLE;
        State->Stages[i].Texture = 0;
        RenDev->DeferredState.Stages[i].ColorOp = D3DTOP_DISABLE;
        RenDev->DeferredState.Stages[i].AlphaOp = D3DTOP_DISABLE;
        RenDev->DeferredState.Textures[i] = 0;
        for (i = State->StagesUsed + 1; (INT)i < RenDev->MaxTextureBlendStages; i++) {
            State->Stages[i].Texture = 0;
            RenDev->DeferredState.Textures[i] = 0;
        }
    }

    RenDev->DeferredState.PixelShader = State->PixelShader;
    if (State->NumPixelShaderConstants) {
        RenDev->DeferredState.SetPixelShaderConstants(State->PixelShaderConstants);
    }
    CurrentState->CommittedPass = State;
}

// Makes an index buffer current, filling the device's copy when the contents changed. Returns the
// bytes that were copied.
INT FD3DRenderInterface::SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex)
{
    UBOOL Changed = 0;
    if (IndexBuffer) {
        QWORD CacheId = IndexBuffer->GetCacheId();
        FD3DIndexBuffer *CachedBuffer = (FD3DIndexBuffer *)RenDev->GetCachedResource(CacheId);
        if (!CachedBuffer) {
            CachedBuffer = new FD3DIndexBuffer(RenDev, CacheId);
        }
        if (CachedBuffer->CachedRevision != IndexBuffer->GetRevision()) {
            CachedBuffer->Cache(IndexBuffer);
            Changed = 1;
        }
        CachedBuffer->LastFrameUsed = RenDev->FrameCounter;
        CurrentState->IndexBuffer = CachedBuffer;
        CurrentState->BaseVertexIndex = BaseVertexIndex;
        RenDev->DeferredState.SetIndices(CachedBuffer->Direct3DIndexBuffer8, BaseVertexIndex);
    } else if (CurrentState->IndexBuffer) {
        CurrentState->IndexBuffer = 0;
        CurrentState->BaseVertexIndex = 0;
        RenDev->DeferredState.SetIndices(0, 0);
    }
    return Changed ? IndexBuffer->GetSize() : 0;
}

// Draws triangles, points or lines, once for each pass of the material.
void FD3DRenderInterface::DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
    INT MaxIndex)
{
    for (INT PassIndex = 0; PassIndex < CurrentState->NumPasses; PassIndex++) {
        SetMaterialState(CurrentState->Passes[PassIndex], CurrentState->CullMode);

        UBOOL FogOverridden = 0;
        if (CurrentState->FogEnabled && CurrentState->CommittedPass->OverrideFogColor) {
            FogOverridden = 1;
            RenDev->DeferredState.SetFogColor(CurrentState->CommittedPass->FogColor);
        }
        RenDev->DeferredState.Commit();

        try {
            if (Type == 0) {
                if (CurrentState->IndexBuffer) {
                    RenDev->Direct3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, MinIndex,
                        MaxIndex - MinIndex + 1, FirstIndex, NumPrimitives);
                } else {
                    RenDev->Direct3DDevice8->DrawPrimitive(D3DPT_TRIANGLELIST, FirstIndex,
                        NumPrimitives);
                }
            } else if (Type == 1) {
                if (CurrentState->IndexBuffer) {
                    RenDev->Direct3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLESTRIP, MinIndex,
                        MaxIndex - MinIndex + 1, FirstIndex, NumPrimitives);
                } else {
                    RenDev->Direct3DDevice8->DrawPrimitive(D3DPT_TRIANGLESTRIP, FirstIndex,
                        NumPrimitives);
                }
            } else if (Type == 2) {
                if (CurrentState->IndexBuffer) {
                    RenDev->Direct3DDevice8->DrawIndexedPrimitive(D3DPT_TRIANGLEFAN, MinIndex,
                        MaxIndex - MinIndex + 1, FirstIndex, NumPrimitives);
                } else {
                    RenDev->Direct3DDevice8->DrawPrimitive(D3DPT_TRIANGLEFAN, FirstIndex,
                        NumPrimitives);
                }
            } else if (Type == 3) {
                if (CurrentState->IndexBuffer) {
                    RenDev->Direct3DDevice8->DrawIndexedPrimitive(D3DPT_POINTLIST, MinIndex,
                        MaxIndex - MinIndex + 1, FirstIndex, NumPrimitives);
                } else {
                    RenDev->Direct3DDevice8->DrawPrimitive(D3DPT_POINTLIST, FirstIndex,
                        NumPrimitives);
                }
            } else if (Type == 4) {
                if (CurrentState->IndexBuffer) {
                    RenDev->Direct3DDevice8->DrawIndexedPrimitive(D3DPT_LINELIST, MinIndex,
                        MaxIndex - MinIndex + 1, FirstIndex, NumPrimitives);
                } else {
                    RenDev->Direct3DDevice8->DrawPrimitive(D3DPT_LINELIST, FirstIndex,
                        NumPrimitives);
                }
            }
        } catch (...) {
        }

        if (FogOverridden) {
            RenDev->DeferredState.FogColor = CurrentState->FogColor;
        }
    }
}

// Lets the default setup turn a material into passes.
void FD3DRenderInterface::SetMaterial(UMaterial *Material, INT *NumPasses)
{
    DefaultSetup.SetMaterial(this, Material, NumPasses);
}

// The colour that the drawn pixels replace while the mouse looks for an object.
const DWORD HitTestColor = 0xfe0d;

// Puts a record of what is drawn next on the hit stack and paints over the pixels at the mouse.
void FD3DRenderInterface::PushHit(const BYTE *Data, INT Count)
{
    UViewport *LockedViewport = RenDev->LockedViewport;
    IDirect3DSurface8 *BackBuffer;
    if (RenDev->Direct3DDevice8->GetRenderTarget(&BackBuffer) < 0) {
        return;
    }
    D3DLOCKED_RECT LockedRect;
    if (BackBuffer->LockRect(&LockedRect, 0, 0) < 0) {
        return;
    }

    INT Index = HitStack.Add(Count);
    appMemcpy(&HitStack(Index), Data, Count);

    switch (LockedViewport->ColorBytes) {
    case 2: {
        _WORD *Dest = (_WORD *)((BYTE *)LockedRect.pBits +
            LockedViewport->HitY * LockedRect.Pitch) + LockedViewport->HitX;
        for (INT Y = 0; Y < LockedViewport->HitYL;
             Y++, Dest = (_WORD *)((BYTE *)Dest + LockedRect.Pitch)) {
            for (INT X = 0; X < LockedViewport->HitXL; X++) {
                HitPixels[X][Y] = Dest[X];
                Dest[X] = (_WORD)HitTestColor;
            }
        }
        break;
    }
    case 3: {
        BYTE *Dest = (BYTE *)LockedRect.pBits + LockedViewport->HitY * LockedRect.Pitch +
            LockedViewport->HitX * 3;
        for (INT Y = 0; Y < LockedViewport->HitYL;
             Y++, Dest += LockedRect.Pitch) {
            for (INT X = 0; X < LockedViewport->HitXL; X++) {
                HitPixels[X][Y] = *(DWORD *)&Dest[X * 3];
                *(DWORD *)&Dest[X * 3] = HitTestColor;
            }
        }
        break;
    }
    case 4: {
        DWORD *Dest = (DWORD *)((BYTE *)LockedRect.pBits +
            LockedViewport->HitY * LockedRect.Pitch) + LockedViewport->HitX;
        for (INT Y = 0; Y < LockedViewport->HitYL;
             Y++, Dest = (DWORD *)((BYTE *)Dest + LockedRect.Pitch)) {
            for (INT X = 0; X < LockedViewport->HitXL; X++) {
                HitPixels[X][Y] = Dest[X];
                Dest[X] = HitTestColor;
            }
        }
        break;
    }
    }

    BackBuffer->UnlockRect();
    BackBuffer->Release();
}

// The start of every record on the hit stack.
struct FHitRecord {
    BYTE unk_0[8];
    FColor Color;                       // 0x8
};

// Takes a record off the hit stack. When the pixels at the mouse were painted since PushHit, the
// record is what the mouse points at.
void FD3DRenderInterface::PopHit(INT Count, UBOOL Force)
{
    UViewport *LockedViewport = RenDev->LockedViewport;
    UBOOL Found = 0;
    FColor HitColor(0, 0, 0, 255);
    IDirect3DSurface8 *BackBuffer;
    if (RenDev->Direct3DDevice8->GetRenderTarget(&BackBuffer) < 0) {
        return;
    }
    D3DLOCKED_RECT LockedRect;
    if (BackBuffer->LockRect(&LockedRect, 0, 0) < 0) {
        return;
    }

    switch (LockedViewport->ColorBytes) {
    case 2: {
        _WORD *Dest = (_WORD *)((BYTE *)LockedRect.pBits +
            LockedViewport->HitY * LockedRect.Pitch) + LockedViewport->HitX;
        for (INT Y = 0; Y < LockedViewport->HitYL;
             Y++, Dest = (_WORD *)((BYTE *)Dest + LockedRect.Pitch)) {
            for (INT X = 0; X < LockedViewport->HitXL; X++) {
                if (Dest[X] != HitTestColor && !Found) {
                    HitColor = FColor((Dest[X] >> 8) & 0xf8, (BYTE)(Dest[X] >> 6) << 2,
                        Dest[X] << 3,
                        255);
                    Found = 1;
                }
                Dest[X] = (_WORD)HitPixels[X][Y];
            }
        }
        break;
    }
    case 3: {
        BYTE *Dest = (BYTE *)LockedRect.pBits + LockedViewport->HitY * LockedRect.Pitch +
            LockedViewport->HitX * 3;
        for (INT Y = 0; Y < LockedViewport->HitYL;
             Y++, Dest += LockedRect.Pitch) {
            for (INT X = 0; X < LockedViewport->HitXL; X++) {
                DWORD Pixel = *(DWORD *)&Dest[X * 3];
                if (Pixel != HitTestColor && !Found) {
                    HitColor = FColor(Pixel + 2, Pixel + 1, Pixel, 255);
                    Found = 1;
                }
                *(DWORD *)&Dest[X * 3] = HitPixels[X][Y];
            }
        }
        break;
    }
    case 4: {
        DWORD *Dest = (DWORD *)((BYTE *)LockedRect.pBits +
            LockedViewport->HitY * LockedRect.Pitch) + LockedViewport->HitX;
        for (INT Y = 0; Y < LockedViewport->HitYL;
             Y++, Dest = (DWORD *)((BYTE *)Dest + LockedRect.Pitch)) {
            for (INT X = 0; X < LockedViewport->HitXL; X++) {
                if (Dest[X] != HitTestColor && !Found) {
                    HitColor = FColor(((BYTE *)&Dest[X])[2], ((BYTE *)&Dest[X])[1],
                        ((BYTE *)&Dest[X])[0], 255);
                    Found = 1;
                }
                Dest[X] = HitPixels[X][Y];
            }
        }
        break;
    }
    }

    BackBuffer->UnlockRect();
    BackBuffer->Release();

    if (Found || Force) {
        ((FHitRecord *)&HitStack(HitStack.Num() - Count))->Color = HitColor;
        if (HitStack.Num() <= *HitSize) {
            HitCount = HitStack.Num();
            appMemcpy(HitData, &HitStack(0), HitStack.Num());
        } else {
            HitCount = 0;
        }
    }
    HitStack.Remove(HitStack.Num() - Count, Count);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Place) { return Place; }
void Driver_612c0(FD3DRenderInterface *RI, void *Memory)
{
    Escape(new(Memory) FD3DRenderInterface);
}
