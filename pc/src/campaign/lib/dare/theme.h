// theme.h -- interactive music: parts that follow each other without a gap, and the voices that play them
#ifndef CAMPAIGN_LIB_DARE_THEME_H
#define CAMPAIGN_LIB_DARE_THEME_H

#include "resource_voice.h"
#include "sound_list.h"

// The error messages speak of themes, their parts, transition voices and linkable themes. The other names are invented.
#define LAST_INDEX 0xfff
#define THEME_ENDED (-2 << 16)
#define TYPE_MULTITRACK_PART 6
#define NO_THEME ((Theme *)-1)
#define NO_THEME_VOICE ((ThemeVoice *)-1)

struct ThemePartEntry {
    tdstBlockResourceMem *resource;
    int random_start;               // guess: the first of several parts that belong together
    int random_end;
    long repeat;
    unsigned long unk_10;
};

struct ThemeResource {
    unsigned long Id;
    tdeTypeResource eType;
    long volume;
    unsigned long loaded;
    unsigned long loop_start;
    ThemePartEntry *transition;
    unsigned long loop_count;       // 0 repeats without end
    long length;
    unsigned long unk_20;
    unsigned long track_mask;       // the tracks that keep playing when the theme starts
    int link_mode;
    long fade_in_time;
    long fade_in_shape;
    long fade_out_time;
    long fade_out_shape;
    int fade_at_once;
    ThemePartEntry *parts;
    long part_count;
};

struct ThemeResourceDisk {
    unsigned long Id;
    tdeTypeResource eType;
    unsigned long unk_08;
    unsigned long part_offset;
    unsigned long unk_10;
    long volume;
    unsigned long loop_start;
    unsigned long loop_count;
    long length;
    unsigned long unk_24;
    long part_count;
    long transition_offset;         // -1 without a transition
    long fade_in_time;              // -1 << 16 takes the values of the game
    long fade_in_shape;
    long fade_out_time;
    long fade_out_shape;
    int fade_at_once;
    unsigned long track_mask;
    int link_mode;
};

// The start of a multitrack resource.
struct MultiTrackPart {
    unsigned long Id;
    tdeTypeResource eType;
    unsigned long unk_08;
    int loaded;
    unsigned long stream;
    unsigned long track_count;
};

// What the GetResource functions return: it refers to the pointer it holds.
template <class T> class ResourceHolder {
public:
    ResourceHolder(T new_value) : value(new_value) {}
    T &operator*() { return value; }

private:
    T value;
};

class ThemePart {
public:
    ThemePart(const ThemePartEntry &entry);
    ThemePart(tdstBlockResourceMem *new_resource);
    ~ThemePart();
    void *operator new(size_t size);
    void operator delete(void *memory);

    ResourceHolder<tdstBlockResourceMem *> GetResource();

private:
    tdstBlockResourceMem *resource;
};

class Theme {
public:
    typedef SoundList<ThemePart *>::Node *Position;

    Theme(ThemeResource *new_resource);
    ~Theme();
    void *operator new(size_t size);
    void operator delete(void *memory);

    ResourceHolder<ThemeResource *> GetResource();
    unsigned long GetIndex();
    long GetTime();
    void SetActive(int new_active);
    void SetTime(long new_time);
    unsigned long GetStart();
    void SetStart(unsigned long new_start);
    int IsRunning();
    ThemePart *GetTransition();
    int GetLinkMode();
    ThemePart *GetFirstPart();
    ThemePart *GetPartAfter(ThemePart *part);
    ThemePart *GetPartAt(unsigned long new_index, long *time_before);
    void SetIndex(unsigned long new_index);
    void PartEnded(ThemePart *part);
    void End();

private:
    Position GetPositionAfter(ThemePart *part);

    ThemeResource *resource;
    ThemePart *transition;
    SoundList<ThemePart *> parts;
    long time;
    unsigned long unk_18;
    int active;
    unsigned long index;
    unsigned long start;
};

// A part that was handed to the renderer, with its theme.
struct ThemeStep {
    ThemeStep(ThemePart *new_part, Theme *new_theme) : part(new_part), theme(new_theme) {}

    ThemePart *part;
    Theme *theme;
};

// Where the next part comes from.
enum NextPartSource { NEXT_NONE = 0, NEXT_SAME_THEME = 2, NEXT_THEME_START = 3, NEXT_TRANSITION = 4, NEXT_SAME_INDEX = 5, NEXT_END = 6 };
enum { THEME_VOICE_NEW = 1, THEME_VOICE_ENDED = 6 };

class ThemeVoice {
public:
    ThemeVoice(long new_link, int new_linkable);
    ~ThemeVoice();
    void *operator new(size_t size);
    void operator delete(void *memory);

    Theme *GetCurrent();
    Theme *GetNext();
    int GetState();
    long GetLink();
    int IsLinkable() { return linkable; }

    void SetTheme(Theme *theme, const VoiceParam *param);
    long Start(const VoiceParam *param, void *owner, long priority);
    void StopTheme(Theme *theme);
    void Pause();
    void Resume();
    int UpdateTheme(Theme *theme, const VoiceParam *param, const MultiLayerControl *control);
    int IsThemeActive(Theme *theme);
    int IsActive();
    int HasTheme(Theme *theme);
    int IsEmpty();
    long GetTime(Theme *theme);
    void PrepareNextPart();
    void PartEnded();
    void CheckFadeOut();

private:
    ThemePart *GetNextPart(int *source);
    void FadeIn();
    void FadeOut();

    int state;
    ResourceVoice *voice;
    long link;
    long next_time;
    Theme *current;
    Theme *playing;
    Theme *next;
    Theme *previous;
    SoundList<Theme *> finished;
    ThemePart *last_part;
    ThemePart *part;
    SoundList<ThemeStep> steps;
    int fade_pending;
    int faded;
    int no_fade;
    int linkable;
};

struct ThemeState {
    unsigned long theme_id;
    long index;
};

class ThemeManager {
public:
    ThemeManager();
    ~ThemeManager();
    void *operator new(size_t size);
    void operator delete(void *memory);

    Theme *Play(long link, ThemeResource *resource, const VoiceParam *param, void *owner, long priority);
    void Stop(Theme *theme);
    void Pause(Theme *theme);
    void Resume(Theme *theme);
    int IsActive(Theme *theme);
    int Update(Theme *theme, const VoiceParam *param, const MultiLayerControl *control);
    long GetTime(Theme *theme);
    void CheckFadeOuts();
    void GetStates(ThemeState *states, long count);

private:
    ThemeVoice *GetLinkedVoice(long link, int hardware);
    ThemeVoice *FindVoice(Theme *theme);
    void RemoveEmptyVoices();

    SoundList<ThemeVoice *> voices;
};

void __stdcall OnNextPartNeeded(ThemeVoice *voice);
void __stdcall OnPartEnded(ThemeVoice *voice);

// The voice of the renderer that joins one part to the next.
ResourceVoice *PlayTransition(ThemeResource *theme, tdstBlockResourceMem *first, tdstBlockResourceMem *following,
                              const VoiceParam *param, void *owner, long priority, ThemeVoice *user);
int UpdateTransition(ResourceVoice *voice, const VoiceParam *param);
int SetNextTransition(ResourceVoice *voice, tdstBlockResourceMem *resource);
void StopTransition(ResourceVoice *voice);
void PauseTransition(ResourceVoice *voice);
void ResumeTransition(ResourceVoice *voice);
long GetTransitionTime(ResourceVoice *voice);
void FadeTrack(long volume, long time, long shape, unsigned long track, unsigned long stream);
int CanUseHardwareStream(tdstBlockResourceMem *resource, const VoiceParam *param);

extern ThemeManager *GThemeManager;
extern tdstBlockResourceMem *GNoResource;

#endif
