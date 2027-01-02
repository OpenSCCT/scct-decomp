// shader_record.cpp -- the list of the shaders that the game has used
#include <set>
#include "../core/files.h"
#include "../core/file_manager.h"
#include "../magma/interface/file_managers.h"
#include "d3d_render_device.h"

// VIEW: part of UD3DRenderDevice, to be joined with d3d/d3d_render_device.h
class UD3DShaderRecorder : public UD3DRenderDevice {
public:
    void RecordShader(const UBOOL *ConstantOptions, const UBOOL *Options, UINT Family);
};

// UD3DRenderDevice::RecordShader: adds the options of a shader to the file of used shaders, each choice once. The name
// is invented.
void UD3DShaderRecorder::RecordShader(const UBOOL *ConstantOptions, const UBOOL *Options, UINT Family)
{
    if (!RecordFile.Num())
        return;
    static std::set<DWORD> Known;
    static TArray<BYTE> Bytes;
    DWORD Bits = 0;
    INT Bit = 0;
    for (INT i = 0; i < 16; i++)
        Bits |= Options[i] << Bit++;
    for (INT j = 0; j < 8; j++)
        Bits |= ConstantOptions[j] << Bit++;
    Bits &= ~0x8000;
    if (Family > 3)
        *(INT *)1 = 1;
    Bits |= Family << 24;
    if (Known.find(Bits) == Known.end()) {
        Known.insert(Bits);
        Bytes.AddItem((BYTE)Bits);
        Bytes.AddItem((BYTE)(Bits >> 8));
        Bytes.AddItem((BYTE)(Bits >> 16));
        Bytes.AddItem((BYTE)(Bits >> 24));
        appSaveArrayToFile(Bytes, *RecordFile, GSecondFileManager);
    }
}
