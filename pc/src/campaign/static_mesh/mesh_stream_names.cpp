// mesh_stream_names.cpp -- the names of the files that static meshes are streamed from, and the writing of such a file
#include "../core/compiled_out_check.h"
#include "../core/file_manager.h"
#include "../core/platform_windows.h"
#include "mesh_stream_views.h"
#include "../core/app_text.h"
#include "../core/fstring_inline.h"
#include "../core/fstring_split_into.h"
#include "../engine/map_names.h"
#include "../level/level.h"

// VIEW: part of UProperty, to be joined with object/property.h
class UCollisionPrimitiveProperty : public UObject {
public:
    UBOOL IsCollisionPrimitive() const;
};

// UCollisionPrimitiveProperty::IsCollisionPrimitive: whether a property is the one named in the text of the binary
UBOOL UCollisionPrimitiveProperty::IsCollisionPrimitive() const
{
    return this ? FString(GetName()) == L"CollisionPrimitive" : 0;
}

// StreamFileBaseName: the name of a stream file without folder and without "_sm.bin"; the name is invented
FString StreamFileBaseName(const TCHAR *Filename)
{
    TCHAR Buffer[64];
    appGetBaseFilename(Filename, Buffer, 64);
    FString Name(Buffer);
    INT Pos = Name.InStr(L"_sm.bin");
    if (Pos > -1)
        return Name.Left(Pos);
    return Name;
}

// FindText: the position of SubStr in Text, or -1. The name is invented.
inline INT FindText(const FString &Text, const FString &SubStr)
{
    return Text.InStr(*SubStr);
}

// UMeshStreamer::GetStreamFile: the stream file of a map, or of the level that is played, below the folder of the map
// files; a name that is one of a stream file already stays without a second ending. The name is invented.
FString UMeshStreamer::GetStreamFile(const TCHAR *MapName)
{
    FString Ending(L"_sm.bin");
    Ending = MapName ? FindText(FString(MapName), Ending) > -1 ? FString(L"") : Ending : Ending;
    FString Path = MapName ? RemoveMapExtension(MapName) + L"\\"
                 : Level ? RemoveMapExtension(Level->GetOuter()->GetName()) + L"\\" : FString(L"");
    return Path += Ending;
}

// UMeshStreamer::GetStreamPath: where the stream file of a map, or of the level that is played, lies. The name is
// invented.
FString UMeshStreamer::GetStreamPath(const TCHAR *MapName)
{
    FString Folder;
    FString Map(MapName ? MapName : L"");
    if (Map.InStr(L"_sm.bin") > -1)
        Map = StreamFileBaseName(MapName);
    FString Ending(L"_sm.bin");
    FString Path = Map.Num() ? RemoveMapExtension(Map) + L"\\"
                 : Level ? RemoveMapExtension(Level->GetOuter()->GetName()) + L"\\" : FString(L"");
    Folder = FString::Printf(L"..\\%sMaps\\", appDataFolder());
    if (Map.Num()) {
        if (Map(1) == ':')
            return RemoveMapExtension(Map) + Ending;
        return Folder + RemoveMapExtension(Map) + Ending;
    }
    if (Level)
        return Folder + RemoveMapExtension(Level->GetOuter()->GetName()) + Ending;
    return FString(L"");
}

// Another stream file that this one shares meshes with: 0x70 bytes. The names are invented.
struct FSharedStream {
    USMStreamer Directory;
    FString     File;           // 0x64
};

// AddFile: adds a file to a list. A cleared element is filled by assignment. The name is invented.
inline INT AddFile(TArray<FString> &Files, const FString &File)
{
    INT Index = Files.AddZeroed();
    Files(Index) = File;
    return Index;
}

// UMeshStreamer::SaveStreamFile: writes the vertices of all meshes of the level that are not in a shared file, and
// the directory. The name is invented.
void UMeshStreamer::SaveStreamFile(const TCHAR *MapName)
{
    if (Level && Level->Model) {
        FString Path = GetStreamPath(MapName);
        if (GMeshStreamers) {
            GMeshStreamers->Empty();
            GMeshStreamers = 0;
        }
        FArchive *Ar = GFileManager->CreateFileWriter(*Path, FILEWRITE_EvenIfReadOnly, GNull);
        check(Ar);
        if (Ar) {
            TArray<UStaticMesh *> Meshes;
            GetMeshStreamer()->Reset();
            CollectStreamed(Meshes);
            TArray<FSharedStream> Shared;
            for (INT i = 0; i < SharedFiles.Num(); i++) {
                if (SharedFiles(i).Num()) {
                    FSharedStream Stream;
                    FString File = GetStreamPath(*SharedFiles(i));
                    FArchive *Reader = GFileManager->CreateFileReader(*File, 0, GNull);
                    if (Reader) {
                        Stream.File = SharedFiles(i);
                        Stream.Directory.VirtualSlot2(*Reader, 1, 0);
                        delete Reader;
                        Shared.AddItem(Stream);
                    } else {
                        appMsgf(0, L"Can't find/share stream file specified: %s", *File);
                    }
                }
            }
            TArray<FStreamEntry> &Entries = GetMeshStreamer()->Entries;
            Entries.Empty();
            Entries.AddZeroed(Meshes.Num());
            for (INT iMesh = 0; iMesh < Meshes.Num(); iMesh++) {
                UStaticMesh *Mesh = Meshes(iMesh);
                FStreamEntry *Same = GetMeshStreamer()->Find(NameText(Mesh));
                check(Same);
                if (Same)
                    appMsgf(0, L"Error: Different staticMesh with same name. This will prevent streaming to work "
                               L"properly. (%s, %s)", Mesh->GetFullName(), Same->FullName);
                FStreamEntry &Entry = Entries(iMesh);
                FStreamEntry *Found = 0;
                INT iShared;
                for (iShared = 0; iShared < Shared.Num(); iShared++) {
                    Found = Shared(iShared).Directory.Find(NameText(Mesh));
                    check(Mesh);
                    if (Found) {
                        // FAKEMATCH: the original leaves the loop without a jump statement into the other branch
                        if (Found->SaveCount == Mesh->SaveCount)
                            goto Share;
                        appMsgf(0, L"Error: The staticmesh %s is not synched with %s currently as a sharable stream "
                                   L"file. Make sure you have retail versions of the pkgs you want to share.",
                                Mesh->GetFullName(), GetStreamPath(*Shared(Found->File).File));
                        Found = 0;
                    }
                }
                if (Found) {
                Share:
                    Entry = *Found;
                    Entry.File = iShared + 1;
                } else {
                    Entry.Name = NameText(Mesh);
                    Entry.FullName = Mesh->GetFullName();
                    Entry.Offset = Ar->Tell();
                    Entry.SaveCount = Mesh->SaveCount;
                    INT VertexSize = Mesh->VertexStream.GetSize();
                    INT ColorSize = Mesh->ColorStream ? Mesh->ColorStream->GetSize() : 0;
                    *Ar << VertexSize << ColorSize;
                    Ar->Serialize(&Mesh->VertexStream.Vertices(0), VertexSize);
                    if (Mesh->ColorStream)
                        Ar->Serialize(&Mesh->ColorStream->Colors(0), ColorSize);
                    INT End = (Ar->Tell() + 511) & ~511;
                    Ar->Seek(End);
                    Entry.Size = End - Entry.Offset;
                }
            }
            check(Ar);
            GetMeshStreamer()->BuildMap();
            TCHAR BaseName[64];
            appGetBaseFilename(*Path, BaseName, 64);
            GetMeshStreamer()->Files.Empty();
            {
                FString ThisFile(BaseName);
                AddFile(GetMeshStreamer()->Files, ThisFile);
            }
            for (INT iFile = 0; iFile < SharedFiles.Num(); iFile++) {
                if (SharedFiles(iFile).Num())
                    AddFile(GetMeshStreamer()->Files, SharedFiles(iFile));
            }
            GetMeshStreamer()->VirtualSlot2(*Ar, 1, 0);
            GetMeshStreamer()->AddMeshes(Meshes);
            Ar->Close();
            delete Ar;
        }
    }
}
