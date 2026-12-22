// versus_ubi_client_cipher.cpp -- the CD key's identities in the accounts file, encrypted
//
// The cipher is the public RC4 stream cipher; its key is the first four letters of a fixed text.
// The section and key names are the file's. Class and method names are ours.
#include "versus_build.h"
#include "versus_ubi_client.h"

extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

#define ACCOUNTS_FILE L"UbiAccounts.ini"
#define CIPHER_KEY "SomeMacAddress"
#define CIPHER_KEY_LENGTH 4

class FConfigCache {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual const TCHAR *GetStr(const TCHAR *Section, INT B, const TCHAR *Key, const TCHAR *File);
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void SetString(const TCHAR *Section, INT B, const TCHAR *Key, const TCHAR *Value,
        const TCHAR *File);
    virtual void Flush(INT A, const TCHAR *File);
    virtual void VirtualSlot12(const TCHAR *File);
};
extern FConfigCache *GConfig;
extern TCHAR GUbiAccountsDir[];

// FUbiClient::Crypt: encrypts or decrypts data in place.
void FUbiClient::Crypt(void *Data, const void *Key, DWORD Length, DWORD KeyLength)
{
    BYTE State[257];
    BYTE KeyBytes[257];
    DWORD i;
    DWORD j = 0;
    for (i = 0; i < 256; i++) {
        State[i] = (BYTE)i;
        if (j == KeyLength)
            j = 0;
        KeyBytes[i] = ((const BYTE *)Key)[j++];
    }
    j = 0;
    for (i = 0; i < 256; i++) {
        j = (j + State[i] + KeyBytes[i]) & 0xff;
        DWORD Swapped = State[i];
        State[i] = State[j];
        State[j] = (BYTE)Swapped;
    }
    j = 0;
    for (DWORD n = 0; n < Length; n++) {
        i = (n + 1) & 0xff;
        j = (j + State[i]) & 0xff;
        DWORD Swapped = State[i];
        State[i] = State[j];
        State[j] = (BYTE)Swapped;
        ((BYTE *)Data)[n] ^= State[(State[i] + Swapped) & 0xff];
    }
}

// FUbiClient::LoadCDKey: reads the key and its two identities; all three must be there.
BYTE FUbiClient::LoadCDKey()
{
    FString File(GUbiAccountsDir);
    File += L"\\";
    File += ACCOUNTS_FILE;
    const TCHAR *Key = GConfig->GetStr(L"CDKEY", 0, L"KEYID", *File);
    if (Key && wcslen(Key) == sizeof(CDKey) * 2) {
        const TCHAR *Activation = GConfig->GetStr(L"CDKEY", 0, L"ACTID", *File);
        if (Activation && wcslen(Activation) == sizeof(ActivationId) * 2) {
            const TCHAR *Global = GConfig->GetStr(L"CDKEY", 0, L"GLOID", *File);
            if (Global && wcslen(Global) == sizeof(GlobalId) * 2) {
                Owner->ParseAuthId(Key, (FAuthId *)CDKey);
                Crypt(CDKey, CIPHER_KEY, sizeof(CDKey), CIPHER_KEY_LENGTH);
                CDKey[sizeof(CDKey) - 1] = 0;
                Owner->ParseAuthId(Activation, (FAuthId *)&ActivationId);
                Crypt(&ActivationId, CIPHER_KEY, sizeof(ActivationId), CIPHER_KEY_LENGTH);
                Owner->ParseAuthId(Global, (FAuthId *)&GlobalId);
                Crypt(&GlobalId, CIPHER_KEY, sizeof(GlobalId), CIPHER_KEY_LENGTH);
                GConfig->VirtualSlot12(*File);
                return 1;
            }
        }
    }
    return 0;
}

// FUbiClient::SaveCDKey
void FUbiClient::SaveCDKey()
{
    BYTE Bytes[sizeof(CDKey)];
    FString File(GUbiAccountsDir);
    File += L"\\";
    File += ACCOUNTS_FILE;
    memcpy(Bytes, CDKey, sizeof(CDKey));
    Crypt(Bytes, CIPHER_KEY, sizeof(CDKey), CIPHER_KEY_LENGTH);
    FString Key = Owner->FormatBytes(Bytes, sizeof(CDKey));
    const TCHAR *KeyText = *Key;
    GConfig->SetString(L"CDKEY", 0, L"KEYID", KeyText, *File);
    *(FGlobalId *)Bytes = ActivationId;
    Crypt(Bytes, CIPHER_KEY, sizeof(ActivationId), CIPHER_KEY_LENGTH);
    FString Activation = Owner->FormatBytes(Bytes, sizeof(ActivationId));
    GConfig->SetString(L"CDKEY", 0, L"ACTID", *Activation, *File);
    *(FGlobalId *)Bytes = GlobalId;
    Crypt(Bytes, CIPHER_KEY, sizeof(GlobalId), CIPHER_KEY_LENGTH);
    FString Global = Owner->FormatBytes(Bytes, sizeof(GlobalId));
    GConfig->SetString(L"CDKEY", 0, L"GLOID", *Global, *File);
    GConfig->Flush(1, *File);
}

// Scaffolding for the link, not part of the unit.
void Driver_Cipher(FUbiClient *Client, INT *Values)
{
    Values[0] = Client[0].LoadCDKey();
    Client[0].SaveCDKey();
    Values[0] = Client[1].LoadCDKey();
    Client[1].SaveCDKey();
}
