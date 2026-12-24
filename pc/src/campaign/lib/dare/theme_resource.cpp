// theme_resource.cpp -- the theme resources of the banks and the way from the resource player to the theme manager

#include "theme.h"

extern ThemeManager *GThemeManager;

void SetTransitionCallbacks(void (__stdcall *next_part_needed)(ThemeVoice *voice));
void SetPartEndedCallback(void (__stdcall *part_ended)(ThemeVoice *voice));
long GetThemeFadeInTime();
long GetThemeFadeInShape();
long GetThemeFadeOutTime();
long GetThemeFadeOutShape();

#define THEME_PART_MESSAGE                                                                         \
    "\nTheme resource only accept TYPE_SAMPLE, TYPE_MULTITRACK or TYPE_SILENCE as a part."

// CheckTheme: reports what is wrong with the parts of a theme
int CheckTheme(ThemeResource *resource)
{
    unsigned long part_count = resource->part_count;

    if (part_count == 0) {
        SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, "\nThe Theme have no part\n", 3);
        return 0;
    }
    if (resource->loop_start >= part_count) {
        return 0;
    }
    ThemePartEntry *entry = resource->parts;
    long group_depth = 0;
    for (long i = 0; i < (long)part_count; i++, entry++) {
        if (entry->resource->bIsLoaded) {
            if (entry->resource->eType != TYPE_SAMPLE && entry->resource->eType != TYPE_MULTITRACK
                && entry->resource->eType != TYPE_SILENCE) {
                SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, THEME_PART_MESSAGE, 3);
                return 0;
            }
            if (entry->random_start) {
                group_depth++;
            }
            if (group_depth > 1) {
                return 0;
            }
            if (entry->random_end) {
                group_depth--;
            }
            if (group_depth < 0) {
                return 0;
            }
        }
    }
    if (group_depth != 0) {
        return 0;
    }
    if (resource->transition && resource->transition->resource->bIsLoaded) {
        switch (resource->transition->resource->eType) {
        case TYPE_SAMPLE:
        case TYPE_MULTITRACK:
        case TYPE_SILENCE:
            break;
        default:
            SND_fn_vDisplayErrorEx(E_uwSndInvalidDynParamForResource, THEME_PART_MESSAGE, 3);
            break;
        }
    }
    return 1;
}

// CheckThemeFadeOuts: starts the fades that are due
void CheckThemeFadeOuts()
{
    GThemeManager->CheckFadeOuts();
}

// InitThemes: makes the theme manager and tells the renderer whom to call
void InitThemes()
{
    GThemeManager = new ThemeManager;
    SetTransitionCallbacks(OnNextPartNeeded);
    SetPartEndedCallback(OnPartEnded);
}

// GetThemeState: 2 when the theme repeats without end, else 1
int GetThemeState(ThemeResource *resource)
{
    return resource->loop_count == 0 ? 2 : 1;
}

// AddThemeErrors: collects what is wrong with the parts of the theme
void AddThemeErrors(ThemeResource *resource, long *errors)
{
    ThemePartEntry *entry = resource->parts;

    for (long i = 0; i < resource->part_count; i++, entry++) {
        AddResourceErrors(entry->resource, errors);
    }
}

// PlayTheme: starts a theme when all its parts are loaded
Theme *PlayTheme(long link, ThemeResource *resource, const VoiceParam *param, void *owner, long priority)
{
    ThemePartEntry *entry = resource->parts;

    for (long i = 0; i < resource->part_count; i++, entry++) {
        if (!entry->resource->bIsLoaded) {
            SND_fn_vDisplayErrorEx(E_uwSndGenericWarning, "One or more parts of Theme is not loaded.", 3);
            return NO_THEME;
        }
    }
    if (GThemeManager) {
        return GThemeManager->Play(link, resource, param, owner, priority);
    }
    return NO_THEME;
}

// UpdateTheme: gives a theme its new parameters
int UpdateTheme(Theme *theme, const VoiceParam *param, const MultiLayerControl *control)
{
    if (GThemeManager) {
        return GThemeManager->Update(theme, param, control);
    }
    return 0;
}

// IsThemeActive: whether a theme still plays
int IsThemeActive(Theme *theme)
{
    if (GThemeManager) {
        return GThemeManager->IsActive(theme);
    }
    return 0;
}

// StopTheme: stops a theme
void StopTheme(Theme *theme)
{
    if (GThemeManager) {
        GThemeManager->Stop(theme);
    }
}

// PauseTheme: pauses a theme
void PauseTheme(Theme *theme)
{
    if (GThemeManager) {
        GThemeManager->Pause(theme);
    }
}

// ResumeTheme: resumes a theme
void ResumeTheme(Theme *theme)
{
    if (GThemeManager) {
        GThemeManager->Resume(theme);
    }
}

// GetThemeTime: the time a theme has played
long GetThemeTime(Theme *theme)
{
    if (GThemeManager) {
        return GThemeManager->GetTime(theme);
    }
    return NO_TIME;
}

// GetThemeLength: the length the sound editor computed
long __stdcall GetThemeLength(ThemeResource *resource)
{
    return resource->length;
}

// SetThemeVolume: sets the volume that is added to that of the theme
int SetThemeVolume(ThemeResource *resource, long volume)
{
    resource->volume = volume;
    return 1;
}

// CopyThemeHeader: fills the plain members from the resource of the file
void CopyThemeHeader(const ThemeResourceDisk *disk, ThemeResource *resource, int unused)
{
    resource->Id = disk->Id;
    resource->eType = disk->eType;
    resource->volume = disk->volume;
    resource->loaded = 1;
    resource->loop_start = disk->loop_start;
    resource->loop_count = disk->loop_count;
    resource->length = disk->length;
    resource->unk_20 = disk->unk_24;
    if (disk->fade_in_time == NO_TIME) {
        resource->fade_in_time = GetThemeFadeInTime();
        resource->fade_in_shape = GetThemeFadeInShape();
    } else {
        resource->fade_in_time = disk->fade_in_time;
        resource->fade_in_shape = disk->fade_in_shape;
    }
    if (disk->fade_out_time == NO_TIME) {
        resource->fade_out_time = GetThemeFadeOutTime();
        resource->fade_out_shape = GetThemeFadeOutShape();
    } else {
        resource->fade_out_time = disk->fade_out_time;
        resource->fade_out_shape = disk->fade_out_shape;
    }
    resource->fade_at_once = disk->fade_at_once;
    resource->link_mode = disk->link_mode;
    resource->track_mask = disk->track_mask;
}

// LoadTheme: builds the resource from the data of a bank
int LoadTheme(const ThemeResourceDisk *disk, ThemeResource *resource, unsigned char *data)
{
    ThemePartEntry *parts = (ThemePartEntry *)(data + disk->part_offset);

    resource->parts = parts;
    resource->part_count = disk->part_count;
    ThemePartEntry *entry = parts;
    for (long i = 0; i < resource->part_count; i++, entry++) {
        entry->resource = SND_fn_pGetBinRes((unsigned long)entry->resource);
    }
    if (disk->transition_offset != -1) {
        resource->transition = (ThemePartEntry *)((unsigned char *)parts + disk->transition_offset);
        resource->transition->resource = SND_fn_pGetBinRes((unsigned long)resource->transition->resource);
    } else {
        resource->transition = 0;
    }
    CopyThemeHeader(disk, resource, 0);
    return CheckTheme(resource);
}

// EndThemes: deletes the theme manager
void EndThemes()
{
    delete GThemeManager;
    GThemeManager = 0;
}
