// log_categories.cpp -- the groups of messages that the command line can turn on
#include "containers.h"

// A group by its name (0x3d8360), as the bits of a mask. A level contains the levels below it. LALL stands for all
// groups, an unknown name for none. The name of the function is invented.
DWORD GetLogCategory(const FString &Name)
{
    if (Name == L"LGRAPHIC")
        return 0x00000002;
    if (Name == L"LRENDER")
        return 0x00000004;
    if (Name == L"LD3D")
        return 0x00000008;
    if (Name == L"LXBOX")
        return 0x00000010;
    if (Name == L"LPAWN")
        return 0x00000020;
    if (Name == L"LAICONTROLLER")
        return 0x00000040;
    if (Name == L"LPLAYERCONTROLLER")
        return 0x00000080;
    if (Name == L"LPHYSIC")
        return 0x00000100;
    if (Name == L"LINVENTORY")
        return 0x00000200;
    if (Name == L"LHUD")
        return 0x00000400;
    if (Name == L"LPATTERN")
        return 0x00000800;
    if (Name == L"LINGREDIENT")
        return 0x00001000;
    if (Name == L"LALAIN")
        return 0x00002000;
    if (Name == L"LDAVID")
        return 0x00004000;
    if (Name == L"LFRED")
        return 0x00008000;
    if (Name == L"LFRANC")
        return 0x00010000;
    if (Name == L"LDAVE")
        return 0x00020000;
    if (Name == L"LANTOINE")
        return 0x00040000;
    if (Name == L"LYANNICK")
        return 0x00080000;
    if (Name == L"LLEVEL1")
        return 0x00100000;
    if (Name == L"LLEVEL2")
        return 0x00300000;
    if (Name == L"LLEVEL3")
        return 0x00700000;
    if (Name == L"LLEVEL4")
        return 0x00f00000;
    if (Name == L"LLEVEL5")
        return 0x01f00000;
    if (Name == L"LCOOP")
        return 0x02000000;
    if (Name == L"LUNUSED2")
        return 0x04000000;
    if (Name == L"LUNUSED3")
        return 0x08000000;
    if (Name == L"LUNUSED4")
        return 0x10000000;
    if (Name == L"LUNUSED5")
        return 0x20000000;
    if (Name == L"LUNUSED6")
        return 0x40000000;
    if (Name == L"LUNUSED7")
        return 0x80000000;
    return Name == L"LALL" ? 0xffffffff : 0;
}
