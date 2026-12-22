// versus_import_vorbisfile.cpp -- calls into vorbisfile.dll that go through the linker's jumps
// Driver_ functions are scaffolding for the link, not part of a unit: the unit is the jump that the
// linker adds because a function is declared without __declspec(dllimport).

struct OggVorbis_File;
struct vorbis_info;

// The reader that a decoder takes its data through: four functions, passed by value.
struct ReaderCallbacks {
    unsigned int ( __cdecl *Read )( void *Buffer, unsigned int Size, unsigned int Count, void *Source );
    int ( __cdecl *Seek )( void *Source, __int64 Offset, int Origin );
    int ( __cdecl *Close )( void *Source );
    long ( __cdecl *Tell )( void *Source );
};

extern "C" {
int __cdecl ov_open_callbacks( void *Source, OggVorbis_File *File, char *Initial, long InitialSize,
    ReaderCallbacks Callbacks );
int __cdecl ov_clear( OggVorbis_File *File );
vorbis_info * __cdecl ov_info( OggVorbis_File *File, int Link );
double __cdecl ov_time_total( OggVorbis_File *File, int Link );
int __cdecl ov_time_seek( OggVorbis_File *File, double Seconds );
int __cdecl ov_raw_seek( OggVorbis_File *File, long Offset );
long __cdecl ov_read( OggVorbis_File *File, char *Buffer, int Size, int BigEndian, int WordSize, int Signed,
    int *Stream );
}

// Driver_Vorbis: scaffolding for the link.
double Driver_Vorbis( OggVorbis_File *File, void *Source, const ReaderCallbacks &Callbacks, char *Buffer )
{
    ov_open_callbacks( Source, File, 0, 0, Callbacks );
    ov_info( File, -1 );
    ov_read( File, Buffer, 1, 0, 2, 1, 0 );
    ov_raw_seek( File, 0 );
    ov_time_seek( File, 0.0 );
    ov_clear( File );
    return ov_time_total( File, -1 );
}
