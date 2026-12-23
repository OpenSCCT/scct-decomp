// client_post_edit_change.cpp -- UClient::PostEditChange (0xe2130)
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/containers.h"
#include "../object/object.h"

template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

enum { CPF_Config = 0x4000 };

class UClass;

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UTexture : public UObject {
public:
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static UClass PrivateStaticClass;

    BYTE  unk_28[0x8c];
    DWORD bMasked : 1; // 0xb4
    DWORD bAlphaTexture : 1;
    DWORD bTwoSided : 1;
    DWORD bRealtime : 1;
    DWORD bParametric : 1;
    DWORD bRealtimeChanged : 1;
};

// Visits every live object of class T.
template <class T> class TObjectIterator {
public:
    TObjectIterator();
    // Empty in retail, and folded with other empty functions at 0x4a550.
    ~TObjectIterator();
    TObjectIterator<T> &operator++()
    {
        while (++Index < Objects->Num()
            && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
            ;
        return *this;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator->() { return (T *)(*Objects)(Index); }

protected:
    TArray<UObject *> *Objects;
    INT                Index;
};

class UEngine : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void Flush(); // slot 28, name invented from its use here
};

class UClient : public UObject {
public:
    virtual void PostEditChange();

    UEngine *Engine;     // 0x28
    BYTE     unk_2c[0x44];
    FLOAT    Brightness; // 0x70
    FLOAT    Contrast;
    FLOAT    Gamma;
};

// UClient::PostEditChange
void UClient::PostEditChange()
{
    Brightness = Clamp(Brightness, 0.f, 1.f);
    Contrast = Clamp(Contrast, 0.f, 2.f);
    Gamma = Clamp(Gamma, 0.5f, 2.5f);

    Engine->Flush();
    for (TObjectIterator<UTexture> It; It; ++It)
        It->bRealtimeChanged = 1;
    SaveConfig(CPF_Config, 0, 1);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ClientPostEditChange(UClient *Client)
{
    Escape(&UObject::GObjObjects);
    Client->UClient::PostEditChange();
}
