// shared_folder.cpp -- the folders of Windows in which the game keeps its files
#include <string.h>
#include "app_strings.h"
#include "windows_api.h"

#define ACL_ACCESS_ALL 0x1fffff                 // STANDARD_RIGHTS_ALL | SPECIFIC_RIGHTS_ALL and the synchronize right
#define SET_ACCESS 2
#define SUB_CONTAINERS_AND_OBJECTS_INHERIT 3
#define TRUSTEE_IS_SID 0
#define TRUSTEE_IS_WELL_KNOWN_GROUP 5
#define SECURITY_WORLD_RID 0
#define SECURITY_DESCRIPTOR_REVISION 1
#define SECURITY_DESCRIPTOR_LENGTH 20
#define LPTR 0x40
#define CSIDL_PERSONAL 0x05                     // the documents of the user
#define CSIDL_LOCAL_APPDATA 0x1c
#define CSIDL_COMMON_APPDATA 0x23
#define CSIDL_FLAG_CREATE 0x8000

struct SID_IDENTIFIER_AUTHORITY { BYTE Value[6]; };

struct TRUSTEE {
    TRUSTEE *pMultipleTrustee;
    INT MultipleTrusteeOperation;
    INT TrusteeForm;
    INT TrusteeType;
    TCHAR *ptstrName;
};

struct EXPLICIT_ACCESS {
    DWORD grfAccessPermissions;
    INT grfAccessMode;
    DWORD grfInheritance;
    TRUSTEE Trustee;
};

__declspec(dllimport) BOOL __stdcall SHGetSpecialFolderPathW(HWND, TCHAR *Path, INT Folder, BOOL Create);
__declspec(dllimport) BOOL __stdcall AllocateAndInitializeSid(SID_IDENTIFIER_AUTHORITY *, BYTE Count, DWORD, DWORD,
                                                              DWORD, DWORD, DWORD, DWORD, DWORD, DWORD, void **Sid);
__declspec(dllimport) DWORD __stdcall SetEntriesInAclW(DWORD Count, EXPLICIT_ACCESS *List, void *OldAcl, void **NewAcl);
__declspec(dllimport) BOOL __stdcall CreateDirectoryW(const TCHAR *Path, SECURITY_ATTRIBUTES *Attributes);
__declspec(dllimport) void *__stdcall LocalAlloc(UINT Flags, DWORD Bytes);
__declspec(dllimport) void *__stdcall LocalFree(void *Memory);
__declspec(dllimport) BOOL __stdcall InitializeSecurityDescriptor(void *Descriptor, DWORD Revision);
__declspec(dllimport) BOOL __stdcall SetSecurityDescriptorDacl(void *Descriptor, BOOL Present, void *Acl, BOOL Defaulted);
__declspec(dllimport) void *__stdcall FreeSid(void *Sid);
__declspec(dllimport) BOOL __stdcall PathAppendW(TCHAR *Path, const TCHAR *More);

// appGetSpecialFolder (0x3d0f40): the folder of the game below one of Windows' folders. It is created with full access for
// everyone. The name is the one that win_main.cpp gives it, invented.
bool appGetSpecialFolder(TCHAR *Path, INT Folder)
{
    if (SHGetSpecialFolderPathW(0, Path, Folder | CSIDL_FLAG_CREATE, 1) < 0)
        return false;

    SID_IDENTIFIER_AUTHORITY World = { 0, 0, 0, 0, 0, 1 };
    void *Everyone = 0;
    void *Acl = 0;
    AllocateAndInitializeSid(&World, 1, SECURITY_WORLD_RID, 0, 0, 0, 0, 0, 0, 0, &Everyone);

    EXPLICIT_ACCESS Access;
    memset(&Access, 0, sizeof(Access));
    Access.grfAccessPermissions = ACL_ACCESS_ALL;
    Access.grfAccessMode = SET_ACCESS;
    Access.grfInheritance = SUB_CONTAINERS_AND_OBJECTS_INHERIT;
    Access.Trustee.TrusteeForm = TRUSTEE_IS_SID;
    Access.Trustee.TrusteeType = TRUSTEE_IS_WELL_KNOWN_GROUP;
    Access.Trustee.ptstrName = (TCHAR *)Everyone;
    SetEntriesInAclW(1, &Access, 0, &Acl);

    void *Descriptor = LocalAlloc(LPTR, SECURITY_DESCRIPTOR_LENGTH);
    InitializeSecurityDescriptor(Descriptor, SECURITY_DESCRIPTOR_REVISION);
    SetSecurityDescriptorDacl(Descriptor, 1, Acl, 0);

    SECURITY_ATTRIBUTES Attributes;
    Attributes.nLength = sizeof(Attributes);
    Attributes.lpSecurityDescriptor = Descriptor;
    Attributes.bInheritHandle = 0;

    if ((Folder | CSIDL_PERSONAL) == CSIDL_PERSONAL) {
        PathAppendW(Path, L"Games");
        CreateDirectoryW(Path, &Attributes);
    } else if ((Folder | CSIDL_LOCAL_APPDATA) == CSIDL_LOCAL_APPDATA
               || (Folder | CSIDL_COMMON_APPDATA) == CSIDL_COMMON_APPDATA) {
        PathAppendW(Path, L"Ubisoft");
        CreateDirectoryW(Path, &Attributes);
    }
    PathAppendW(Path, L"Tom Clancy's Splinter Cell Chaos Theory");
    CreateDirectoryW(Path, &Attributes);

    LocalFree(Acl);
    LocalFree(Descriptor);
    FreeSid(Everyone);
    return true;
}
