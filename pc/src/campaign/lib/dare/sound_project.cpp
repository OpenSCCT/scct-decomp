// sound_project.cpp -- loads the project file of the sound library

#include "sound_project.h"
#include "rdsound3d.h"
#include "sound_tool.h"

extern "C" {
#include "bank_layout.h"
#include "event_names.h"
#include "snddata.h"
#include "sndfile.h"
#include "sndstr.h"
}

#include <string.h>

// The library's word for this file is sndldbin.c. The names are invented unless a message of the
// program or an export says otherwise.

#define PROJECT_NAME_LENGTH 0x20
#define RENDERER_DATA_VERSION 2
#define FROM_FIXED(value) ((value) * (1.0f / 65536.0f))
#define ROLL_OFF_FROM_FIXED(value) ((value) == -1 ? -1.0f : FROM_FIXED(value))
#define RELOCATE(list, data)                                        \
    if ((list).count && (data)) {                                   \
        *(unsigned char **)&(list).items += (unsigned long)(data);  \
    } else {                                                        \
        (list).items = 0;                                           \
    }

#define NO_INDEX (-1)
#define RESOLVE_EVENT(event)                                               \
    if ((long)(event) != NO_INDEX) {                                       \
        (event) = (SoundEvent *)SND_fn_pGetBinEvent((unsigned long)(event)); \
    } else {                                                               \
        (event) = 0;                                                       \
    }
#define RESOLVE_RESOURCE(resource)                                         \
    if ((long)(resource) != NO_INDEX) {                                    \
        (resource) = SND_fn_pGetBinRes((unsigned long)(resource));         \
    } else {                                                               \
        (resource) = 0;                                                    \
    }

// The words that g_stProjectDesc names in the older files are the member desc.
extern ProjectFile GProjectFile;
extern char GProjectName[PROJECT_NAME_SIZE];

// AppendProjectSuffix: adds the suffix of the project files to a name
int AppendProjectSuffix(char *name)
{
    char suffix[] = ".SPx";

    if (strlen(name) > PROJECT_NAME_LENGTH) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "ERROR: Filename is too long.");
        return 0;
    }
    suffix[3] = '0';
    strcat(name, suffix);
    return 1;
}

// LoadProject: loads the project file and what it says for the whole library
int __stdcall LoadProject(const char *name)
{
    unsigned char *data = 0;
    SndFile file = SND_FILE_INVALID;
    ProjectFile *memory = 0;
    char file_name[0x28];
    char path[0x100];
    int major;
    int minor;
    int build;
    FloatRollOff roll_off;
    long i;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBIN_C_FILE, 419);
    do {
        if (strlen(name) > PROJECT_NAME_SIZE) {
            SND_fn_vDisplayError(E_uwSndCannotOpenFile, "ERROR: Project name length is too long.");
            break;
        }
        strncpy(GProjectName, name, strlen(name) + 1);
        strncpy(file_name, name, strlen(name) + 1);
        if (!AppendProjectSuffix(file_name)) {
            break;
        }
        ResolveMasterFileName(file_name, path, sizeof(path));
        file = SND_fn_hOpenFileReadSnd(path);
        if (file == SND_FILE_INVALID) {
            SND_fn_vDisplayError(E_uwSndCannotOpenFile, "ERROR: Cannot open project file.");
            break;
        }
        memory = (ProjectFile *)SND_fn_pvMallocSnd(sizeof(ProjectFile));
        if (!memory) {
            SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                                 "ERROR: Cannot allocate sufficient memory to load project file.");
            break;
        }
        if (SND_fn_ulReadFileSnd(file, sizeof(ProjectFile), memory) != sizeof(ProjectFile)) {
            SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                 "ERROR: Error reading, project file is corrupted.");
            break;
        }
        SND_fn_vMemCopySnd(&GProjectFile, memory, sizeof(ProjectFile));
        SND_fn_vFreeSnd(memory);
        memory = 0;
        GetEngineVersion(&major, &minor, &build);
        if (GProjectFile.version != (major << 16) + minor) {
            SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                 "ERROR: Obsolete project file; DARE's version and project's "
                                 "version doesn't match.");
            break;
        }
        if (GProjectFile.name_length != PROJECT_NAME_LENGTH) {
            SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                 "ERROR: Obsolete project file; DARE's name length and project's "
                                 "name length doesn't match.");
            break;
        }
        if (SND_fn_ulSeekFileSnd(file, GProjectFile.data_offset, 0) != GProjectFile.data_offset) {
            SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                 "ERROR: Error seeking, project file is corrupted.");
            break;
        }
        if (GProjectFile.desc.bLocalised) {
            if (strcmp(SND_fn_szGetCurrentLangDirectory(), "") == 0) {
                SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                     "ERROR: This project is localised and you have not set any "
                                     "language.");
                break;
            }
        }
        if (GProjectFile.data_size) {
            data = (unsigned char *)SND_fn_pvMallocSnd(GProjectFile.data_size);
            if (!data) {
                SND_fn_vDisplayError(E_uwSndMemoryAllocError,
                                     "ERROR: Cannot allocate sufficient memory to load project "
                                     "file.");
                break;
            }
            if (SND_fn_ulReadFileSnd(file, GProjectFile.data_size,
                                     data) != GProjectFile.data_size) {
                SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                     "ERROR: Error reading, project file is corrupted.");
                break;
            }
        }
        RELOCATE(GProjectFile.reverbs, data);
        RELOCATE(GProjectFile.occlusions, data);
        RELOCATE(GProjectFile.track_channels, data);
        RELOCATE(GProjectFile.named_resources, data);
        if (GProjectFile.banks.count && data) {
            BankDescriptor *bank;

            GProjectFile.banks.items =
                (BankDescriptor *)((unsigned char *)GProjectFile.banks.items +
                                                          (unsigned long)data);
            bank = GProjectFile.banks.items;
            for (i = 0; i < GProjectFile.banks.count; i++, bank++) {
                if (bank->file_count == 0) {
                    bank->files = 0;
                } else {
                    *(unsigned char **)&bank->files += (unsigned long)data;
                }
            }
        } else {
            GProjectFile.banks.items = 0;
        }
        if (GProjectFile.toc.size) {
            GProjectFile.toc.data += (unsigned long)data;
            if (GProjectFile.renderer.version == RENDERER_DATA_VERSION) {
                for (i = 0; i < 2; i++) {
                    if (GProjectFile.renderer.blocks[i].size && data) {
                        *(unsigned char **)&GProjectFile.renderer.blocks[i].data +=
                            (unsigned long)data;
                    } else {
                        GProjectFile.renderer.blocks[i].data = 0;
                    }
                }
            }
            SetStreamBufferTime(GProjectFile.stream_buffer_time);
            SetReverbEffects(&GProjectFile.reverbs);
            SetOcclusionMaterials(&GProjectFile.occlusions);
            SetTrackChannels(&GProjectFile.track_channels);
            SetNamedResources(&GProjectFile.named_resources);
            SetBankDescriptors(&GProjectFile.banks);
            SetSndToc(&GProjectFile.toc);
            SetProjectUnk1c(GProjectFile.unk_20);
            SetProjectUnk20(GProjectFile.unk_24);
            SetProjectUnk24(GProjectFile.unk_28);
            SetProjectUnk28(GProjectFile.unk_2c);
            SetProjectUnk2c(GProjectFile.unk_30);
            SetProjectUnk30(GProjectFile.unk_34);
            SetObstructionFactor(GProjectFile.obstruction_factor);
            SetStreamCount(GProjectFile.stream_count);
            SetProjectUnk08(GProjectFile.unk_14);
            if (!SetRendererProjectData(&GProjectFile.renderer)) {
                break;
            }
            GProjectFile.reverbs.items = 0;
            GProjectFile.reverbs.count = 0;
            GProjectFile.occlusions.items = 0;
            GProjectFile.occlusions.count = 0;
            GProjectFile.track_channels.items = 0;
            GProjectFile.track_channels.count = 0;
            GProjectFile.named_resources.items = 0;
            GProjectFile.named_resources.count = 0;
            GProjectFile.banks.items = 0;
            GProjectFile.banks.count = 0;
            GProjectFile.toc.data = 0;
            GProjectFile.toc.size = 0;
            SetThemeFadeInTime(GProjectFile.fades.theme_in);
            SetThemeFadeOutTime(GProjectFile.fades.theme_out);
            SetDefaultFadeIn(GProjectFile.fades.fade_in);
            SetDefaultFadeOut(GProjectFile.fades.fade_out);
            SetDefaultCrossFade(GProjectFile.fades.cross);
            SetDefaultVolumeFade(GProjectFile.fades.volume);
            SetThemeFadeInShape(GProjectFile.fades.theme_in_type);
            SetThemeFadeOutShape(GProjectFile.fades.theme_out_type);
            SetDefaultFadeInType(GProjectFile.fades.fade_in_type);
            SetDefaultFadeOutType(GProjectFile.fades.fade_out_type);
            SetDefaultCrossFadeType(GProjectFile.fades.cross_type);
            SetDefaultVolumeFadeType(GProjectFile.fades.volume_type);
            roll_off.saturation = FROM_FIXED(GProjectFile.roll_off.rDistSatur);
            roll_off.background = ROLL_OFF_FROM_FIXED(GProjectFile.roll_off.rDistBackGround);
            roll_off.transition = ROLL_OFF_FROM_FIXED(GProjectFile.roll_off.rDistTransitLinear);
            roll_off.inaudible = ROLL_OFF_FROM_FIXED(GProjectFile.roll_off.rDistInaudible);
            SetStandardRollOff(&roll_off);
            sound_set_event_name_support(GProjectFile.event_name_support);
            if (data) {
                SND_fn_vFreeSnd(data);
                data = 0;
            }
            if (SND_fn_lStriCmp(GProjectFile.desc.cMode, "MAP ") == 0) {
                gs_eLoadProjectType = SND_E_DATALOADMODE_MAP;
                if (!InitMaps()) {
                    break;
                }
            } else if (SND_fn_lStriCmp(GProjectFile.desc.cMode, "BANK") == 0) {
                gs_eLoadProjectType = SND_E_DATALOADMODE_BANK;
                if (!StartBanks()) {
                    break;
                }
            } else {
                break;
            }
            SND_fn_vCloseFileSnd(file);
            if (RestorePlatformOutput() == 1) {
                gs_bInitProjectDone = 1;
                SND_fn_vQuitCriticalSectionThreadSnd();
                return gs_bInitProjectDone;
            }
        } else {
            GProjectFile.toc.data = 0;
            SND_fn_vDisplayError(E_uwSndErrorReadingFile,
                                 "ERROR: Error reading, Size of SndToc is 0.");
        }
    } while (0);

    gs_bInitProjectDone = 0;
    SND_fn_vDisplayError(E_uwSndGenericWarning, "ERROR: Cannot initialize project.");
    if (memory) {
        SND_fn_vFreeSnd(memory);
    }
    if (data) {
        SND_fn_vFreeSnd(data);
    }
    GProjectFile.reverbs.items = 0;
    GProjectFile.reverbs.count = 0;
    GProjectFile.occlusions.items = 0;
    GProjectFile.occlusions.count = 0;
    GProjectFile.named_resources.items = 0;
    GProjectFile.named_resources.count = 0;
    GProjectFile.track_channels.items = 0;
    GProjectFile.track_channels.count = 0;
    FreeFileTables();
    GProjectFile.toc.data = 0;
    GProjectFile.toc.size = 0;
    if (file != SND_FILE_INVALID) {
        SND_fn_vCloseFileSnd(file);
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
    return 0;
}

// FreeProjectLists: gives the library empty lists in place of those of the project
int FreeProjectLists()
{
    if (gs_bInitProjectDone) {
        SetReverbEffects(&GProjectFile.reverbs);
        SetOcclusionMaterials(&GProjectFile.occlusions);
        SetTrackChannels(&GProjectFile.track_channels);
        SetNamedResources(&GProjectFile.named_resources);
        FreeBankDescriptors();
    }
    return 1;
}

// CloseProject: unloads the project with its maps or banks
int CloseProject()
{
    int is_closed;

    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBIN_C_FILE, 877);
    if (!gs_bInitProjectDone) {
        SND_fn_vQuitCriticalSectionThreadSnd();
        return 0;
    }
    switch (gs_eLoadProjectType) {
    case SND_E_DATALOADMODE_BANK:
        is_closed = EndBanks();
        break;
    case SND_E_DATALOADMODE_MAP:
        is_closed = EndMaps();
        break;
    default:
        SND_fn_vDisplayError(E_uwSndFatalErr,
                             "ERROR: Cannot get binary event, load mode is not valid.");
        is_closed = 0;
        break;
    }
    is_closed = is_closed && FreeProjectLists();
    gs_bInitProjectDone = 0;
    FreeFileTables();
    ShutDownPlatform();
    SND_fn_vQuitCriticalSectionThreadSnd();
    return is_closed;
}

// InitEvent: turns the indices of a loaded event into addresses
int __stdcall InitEvent(SoundEvent *event, unsigned char *data)
{
    switch (event->type) {
    case EVENT_STOP:
        RESOLVE_EVENT(event->stop.stopped);
        event->loaded = 1;
        return event->loaded;
    case EVENT_STOP_AND_GO:
        RESOLVE_EVENT(event->stop_and_go.stopped);
        RESOLVE_EVENT(event->stop_and_go.started);
        event->loaded = 1;
        return event->loaded;
    case EVENT_PLAY:
        RESOLVE_RESOURCE(event->play.resource);
        event->loaded = 1;
        return event->loaded;
    case EVENT_PLAY_PITCHED:
    case EVENT_PLAY_VOLUME:
    case EVENT_PLAY_PANNED:
        RESOLVE_RESOURCE(event->extra.resource);
        event->loaded = 1;
        return event->loaded;
    case EVENT_PLAY_ALL_EXTRAS:
        RESOLVE_RESOURCE(event->extras.resource);
        event->loaded = 1;
        return event->loaded;
    case EVENT_SWITCH:
        if (event->selection.choice_count && data) {
            *(unsigned char **)&event->selection.choices += (unsigned long)data;
        } else {
            event->selection.choices = 0;
        }
        RESOLVE_EVENT(event->selection.default_event);
        event->loaded = 1;
        return event->loaded;
    case EVENT_STOP_ALL:
    case EVENT_CHANGE_THEME:
    case EVENT_CHANGE_VOLUME:
        break;
    default:
        SND_fn_vDisplayError(E_uwSndInvalidTypeOfEvent,
                             "ERROR: Cannot init binary event, unknown event type.");
        event->loaded = 0;
        return 0;
    }
    event->loaded = 1;
    return event->loaded;
}

// GetEventCount: the number of loaded events
long GetEventCount()
{
    switch (gs_eLoadProjectType) {
    case SND_E_DATALOADMODE_BANK:
        return GetBankEventCount();
    case SND_E_DATALOADMODE_MAP:
        return GetMapEventCount();
    default:
        SND_fn_vDisplayError(E_uwSndFatalErr, "ERROR: Cannot resolve event pointer with editor Id, "
                                             "load mode is not valid.");
        return 0;
    }
}

// GetEventIds: the ids of the loaded events
int __stdcall GetEventIds(unsigned long *ids, unsigned long size)
{
    switch (gs_eLoadProjectType) {
    case SND_E_DATALOADMODE_BANK:
        return GetBankEventIds(ids, size);
    case SND_E_DATALOADMODE_MAP:
        return GetMapEventIds(ids, size);
    default:
        SND_fn_vDisplayError(E_uwSndFatalErr, "ERROR: Cannot resolve event pointer with editor Id, "
                                             "load mode is not valid.");
        return 0;
    }
}

// sound_on_language_changed: loads the data of the new language
extern "C" void __cdecl sound_on_language_changed(void)
{
    SND_fn_vEnterCriticalSectionThreadSnd_();
    SND_fn_vMouchardThreadsnd(SNDLDBIN_C_FILE, 1158);
    if (gs_bInitProjectDone && GProjectFile.desc.bLocalised) {
        switch (gs_eLoadProjectType) {
        case SND_E_DATALOADMODE_BANK:
            ReloadBanks();
            break;
        case SND_E_DATALOADMODE_MAP:
            ReloadMaps();
            break;
        default:
            SND_fn_vDisplayError(E_uwSndFatalErr, "ERROR: Cannot resolve event pointer with editor "
                                                 "Id, load mode is not valid.");
            break;
        }
    }
    SND_fn_vQuitCriticalSectionThreadSnd();
}

// GetProjectLoadMode: whether the project uses banks or maps
long GetProjectLoadMode()
{
    if (!gs_bInitProjectDone) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "ERROR: Project has not been initialized yet.");
        return SND_E_DATALOADMODE_INVALID;
    }
    return gs_eLoadProjectType;
}

// IsProjectLocalised: whether the project has sounds of its own for every language
int IsProjectLocalised()
{
    if (!gs_bInitProjectDone) {
        SND_fn_vDisplayError(E_uwSndGenericWarning, "ERROR: Project has not been initialized yet.");
        return 0;
    }
    return GProjectFile.desc.bLocalised;
}

// GetEventId: the id that the sound editor gave an event
long GetEventId(const SoundEvent *event)
{
    if (!event) {
        return -1;
    }
    return event->id;
}

// SetSoftwareOnly: keeps every voice in software
void SetSoftwareOnly(int software)
{
    RDSound3D::SetSoftwareOnly(software);
}

// Set3DAlgorithm: chooses the algorithm for sounds in space
void Set3DAlgorithm(int quality)
{
    RDSound3D::Set3DAlgorithm(quality);
}

// GetRoomEffect: the room effect of the listener
long GetRoomEffect()
{
    return GetPlatformRoomEffect();
}

// GetOpenDevice: the device that the renderer plays on
IDirectSound8 *GetOpenDevice()
{
    return RDSound3D::GetOpenDevice();
}
