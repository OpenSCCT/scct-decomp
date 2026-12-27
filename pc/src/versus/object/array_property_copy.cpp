#include "../build.h"
#include "native_properties.h"
#include "../core/array_add_zeroed.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
static const DWORD CPF_CompactArray = 0x80000000;
static const DWORD CPF_NeedCtorLink = 0x00400000;

void UArrayProperty::CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject)
{
    INT Size = Inner->ElementSize;
    if (PropertyFlags & CPF_CompactArray)
    {
        FSArray *SrcArray = static_cast<FSArray *>(Src);
        FSArray *DestArray = static_cast<FSArray *>(Dest);
        DestArray->Empty();
        if (Inner->PropertyFlags & CPF_NeedCtorLink)
        {
            DestArray->AddZeroed(Size, SrcArray->ArrayNum);
            BYTE *SrcData = (BYTE *)SrcArray->Data;
            BYTE *DestData = (BYTE *)DestArray->Data;
            for (INT i = DestArray->ArrayNum; i > 0; i--)
            {
                Inner->CopyCompleteValue(DestData, SrcData, SuperObject);
                DestData += Size;
                SrcData += Size;
            }
        }
        else
        {
            DestArray->Add(SrcArray->ArrayNum, Size);
            appMemcpy(DestArray->Data, SrcArray->Data, SrcArray->ArrayNum * Size);
        }
    }
    else
    {
        FArray *SrcArray = static_cast<FArray *>(Src);
        FArray *DestArray = static_cast<FArray *>(Dest);
        DestArray->Empty(Size, SrcArray->ArrayNum);
        if (Inner->PropertyFlags & CPF_NeedCtorLink)
        {
            DestArray->AddZeroed(Size, SrcArray->ArrayNum);
            BYTE *SrcData = static_cast<BYTE *>(SrcArray->Data);
            BYTE *DestData = static_cast<BYTE *>(DestArray->Data);
            for (INT i = DestArray->ArrayNum; i > 0; i--)
            {
                Inner->CopyCompleteValue(DestData, SrcData, SuperObject);
                DestData += Size;
                SrcData += Size;
            }
        }
        else
        {
            DestArray->Add(SrcArray->ArrayNum, Size);
            appMemcpy(DestArray->Data, SrcArray->Data, SrcArray->ArrayNum * Size);
        }
    }
}

void UArrayProperty::DestroyValue(void *Dest)
{
    if (Offset == 0 && Outer->IsA(&UClass::PrivateStaticClass))
        return;
    if (PropertyFlags & CPF_CompactArray)
    {
        FSArray *DestArray = static_cast<FSArray *>(Dest);
        if (Inner->PropertyFlags & CPF_NeedCtorLink)
        {
            INT Size = Inner->ElementSize;
            BYTE *DestData = static_cast<BYTE *>(DestArray->Data);
            for (INT i = DestArray->ArrayNum; i > 0; i--)
            {
                Inner->DestroyValue(DestData);
                DestData += Size;
            }
        }
        if (DestArray->Data)
        {
            GMalloc->Free(DestArray->Data);
            DestArray->Data = 0;
        }
        DestArray->ArrayNum = 0;
    }
    else
    {
        FArray *DestArray = static_cast<FArray *>(Dest);
        if (Inner->PropertyFlags & CPF_NeedCtorLink)
        {
            INT Size = Inner->ElementSize;
            BYTE *DestData = static_cast<BYTE *>(DestArray->Data);
            for (INT i = DestArray->ArrayNum; i > 0; i--)
            {
                Inner->DestroyValue(DestData);
                DestData += Size;
            }
        }
        if (DestArray->Data)
        {
            GMalloc->Free(DestArray->Data);
            DestArray->Data = 0;
        }
        DestArray->ArrayNum = DestArray->ArrayMax = 0;
    }
}
