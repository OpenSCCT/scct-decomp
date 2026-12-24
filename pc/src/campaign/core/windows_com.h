// windows_com.h -- the COM base interface, its identifiers and result codes
#ifndef CAMPAIGN_CORE_WINDOWS_COM_H
#define CAMPAIGN_CORE_WINDOWS_COM_H

typedef long HRESULT;

#define S_OK ((HRESULT)0L)
#define E_NOINTERFACE ((HRESULT)0x80004002L)
#define E_FAIL ((HRESULT)0x80004005L)
#define E_OUTOFMEMORY ((HRESULT)0x8007000eL)
#define SUCCEEDED(hr) ((HRESULT)(hr) >= 0)
#define FAILED(hr) ((HRESULT)(hr) < 0)

struct _GUID
{
    unsigned long Data1;
    unsigned short Data2;
    unsigned short Data3;
    unsigned char Data4[8];
};
typedef struct _GUID GUID;

extern "C" __declspec(selectany) const GUID IID_IUnknown =
    {0, 0, 0, {0xc0, 0, 0, 0, 0, 0, 0, 0x46}};

struct IUnknown {
    virtual HRESULT __stdcall QueryInterface(const GUID &InterfaceId, void **Object) = 0;
    virtual unsigned long __stdcall AddRef() = 0;
    virtual unsigned long __stdcall Release() = 0;
};

#endif // CAMPAIGN_CORE_WINDOWS_COM_H
